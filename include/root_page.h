#pragma once

#include <Arduino.h>

static const char ROOT_PAGE[] PROGMEM = R"ROOTPAGE(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>Warmwater Recirculation Pump</title>
  <!-- IOTWEBCONF_STYLE -->
  <!-- IOTWEBCONF_HEAD_END -->
  <h1>Warmwater Recirculation Pump</h1>
  <p id="configError" class="error" role="alert"></p>
  <p id="statusError" class="error" role="alert"></p>
  <p id="historyError" class="error" role="alert"></p>
  <fieldset>
    <legend>MQTT</legend>
    <table>
      <tr><td>server:</td><td id="mqttServer"></td></tr>
      <tr><td>topic path:</td><td id="mqttTopicPath"></td></tr>
      <tr><td>heater status topic:</td><td id="mqttHeaterStatus"></td></tr>
      <tr><td>external pump start topic:</td><td id="mqttPump"></td></tr>
      <tr><td>thermal desinfection topic:</td><td id="mqttDesinfection"></td></tr>
      <tr><td>system pressure topic:</td><td id="mqttPressureTopic"></td></tr>
      <tr><td>status:</td><td id="mqttConnection"></td></tr>
      <tr><td>last disconnect reason:</td><td id="mqttDisconnectReason"></td></tr>
      <tr><td>last disconnect:</td><td id="mqttDisconnectTime"></td></tr>
    </table>
  </fieldset>
  <fieldset>
    <legend>NTP</legend>
    <table>
      <tr><td>server:</td><td id="ntpServer"></td></tr>
      <tr><td>timezone:</td><td id="ntpTimezone"></td></tr>
      <tr><td>actual local time:</td><td id="localTime"></td></tr>
    </table>
  </fieldset>
  <fieldset>
    <legend>Temperature</legend>
    <table>
      <tr><td>out:</td><td><span id="tempOutName"></span> / <span id="tempOut"></span>&#8451;</td></tr>
      <tr><td>return:</td><td><span id="tempRetName"></span> / <span id="tempRet"></span>&#8451;</td></tr>
      <tr><td>internal:</td><td><span id="tempIntName"></span> / <span id="tempInt"></span>&#8451;</td></tr>
      <tr><td>return off diff.:</td><td id="tempRetDiff"></td></tr>
      <tr><td>temperature trigger:</td><td><span id="tempDiffTrigger"></span>&#8451;</td></tr>
    </table>
  </fieldset>
  <fieldset>
    <legend>Valve</legend>
    <table>
      <tr><td>pressure high:</td><td id="valvePressureHigh"></td></tr>
      <tr><td>pressure low:</td><td id="valvePressureLow"></td></tr>
      <tr><td>system pressure:</td><td><span id="valvePressure"></span> / <span id="valvePressureAvg"></span> avg.</td></tr>
    </table>
  </fieldset>
  <fieldset>
    <legend>Status</legend>
    <p>status pump: <span id="pumpStatus"></span></p>
    <p>pump: <span id="pumpRunning"></span></p>
    <p>status valve: <span id="valveStatus"></span> <a id="valveReset" href="/resetValveError" hidden>reset</a></p>
    <p>valve: <span id="valveState"></span></p>
    <h3>20 Last valve actions</h3>
    <div id="valveHistory"></div>
    <h3>20 Last pump actions</h3>
    <div id="pumpHistory"></div>
    <p>uptime: <span id="uptime"></span></p>
    <p>last reset reason: <span id="resetReason"></span></p>
    <p>Firmware: running <span id="runningFirmware"></span> - OTA updates <span id="nextFirmware"></span></p>
  </fieldset>
  <p>Go to <a href="/config">Configuration</a></p>
  <script>
    const setText = (id, value) => {
      document.getElementById(id).textContent = value == null ? "" : value;
    };
    const showHistory = (id, entries) => {
      const list = document.getElementById(id);
      list.textContent = "";
      entries.forEach((entry, index) => {
        list.appendChild(document.createTextNode(
          String(index + 1).padStart(2, "0") + ": " + entry
        ));
        list.appendChild(document.createElement("br"));
      });
    };
    const fetchJson = async (path) => {
      const response = await fetch(path, { cache: "no-store" });
      if (!response.ok) throw new Error("HTTP " + response.status);
      return response.json();
    };
    const loadConfig = async () => {
      try {
        const data = await fetchJson("/api/root/config");
        setText("mqttServer", data.mqttServer);
        setText("mqttTopicPath", data.mqttTopicPath);
        setText("mqttHeaterStatus", data.mqttHeaterStatusTopic + " - " + data.mqttHeaterStatusValue);
        setText("mqttPump", data.mqttPumpTopic + " - " + data.mqttPumpValue);
        setText("mqttDesinfection", data.mqttDesinfectionTopic + " - " + data.mqttDesinfectionValue);
        setText("mqttPressureTopic", data.mqttPressureTopic);
        setText("ntpServer", data.ntpServer);
        setText("ntpTimezone", data.ntpTimezone);
        setText("tempOutName", data.tempOutName);
        setText("tempRetName", data.tempRetName);
        setText("tempIntName", data.tempIntName);
        setText("tempRetDiff", data.tempRetDiff);
        setText("tempDiffTrigger", data.tempDiffTrigger);
        setText("valvePressureHigh", data.valvePressureHigh);
        setText("valvePressureLow", data.valvePressureLow);
        setText("runningFirmware", data.runningFirmware);
        setText("nextFirmware", data.nextFirmware);
      } catch (error) {
        setText("configError", "Unable to load configuration: " + error.message);
      }
    };
    const refreshStatus = async () => {
      try {
        const data = await fetchJson("/api/root/status");
        setText("statusError", "");
        setText("mqttConnection", data.mqttConnected ? "connected" : "disconnected");
        setText("mqttDisconnectReason", data.mqttDisconnectReason);
        setText("mqttDisconnectTime", data.mqttDisconnectTime);
        setText("localTime", data.localTime);
        setText("tempOut", Number(data.tempOut).toFixed(2));
        setText("tempRet", Number(data.tempRet).toFixed(2));
        setText("tempInt", Number(data.tempInt).toFixed(2));
        setText("valvePressure", data.valvePressure);
        setText("valvePressureAvg", data.valvePressureAvg);
        setText("pumpStatus", data.pumpStatus);
        setText("pumpRunning", data.pumpRunning ? "running" : "stopped");
        setText("valveStatus", data.valveError ? "error" : "ok");
        document.getElementById("valveReset").hidden = !data.valveError;
        setText("valveState", data.valveOpen
          ? "open (" + data.valveDurationMinutes.toFixed(0) + " min)"
          : "closed (opened for " + data.valveDurationMinutes.toFixed(0) + " min)");
        setText("uptime", data.uptime);
        setText("resetReason", data.resetReason);
      } catch (error) {
        setText("statusError", "Unable to refresh status: " + error.message);
      }
    };
    const refreshHistory = async () => {
      try {
        const data = await fetchJson("/api/root/history");
        setText("historyError", "");
        showHistory("valveHistory", data.valveHistory);
        showHistory("pumpHistory", data.pumpHistory);
      } catch (error) {
        setText("historyError", "Unable to refresh history: " + error.message);
      }
    };
    loadConfig();
    setInterval(loadConfig, 10000);
    refreshStatus();
    setInterval(refreshStatus, 1000);
    refreshHistory();
    setInterval(refreshHistory, 5000);
  </script>
  <!-- IOTWEBCONF_END -->
)ROOTPAGE";
