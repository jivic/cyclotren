(() => {
  "use strict";

  const WS_TIMEOUT_MS = 5000;
  const RECONNECT_DELAY_MS = 2000;
  const PING_INTERVAL_MS = 2500;

  const connBadge = document.getElementById("connBadge");
  const sessionBadge = document.getElementById("sessionBadge");
  const rpmValue = document.getElementById("rpmValue");
  const speedValue = document.getElementById("speedValue");
  const timeValue = document.getElementById("timeValue");
  const distanceValue = document.getElementById("distanceValue");
  const heartRateValue = document.getElementById("heartRateValue");
  const heartRateUnit = document.getElementById("heartRateUnit");

  const btnStart = document.getElementById("btnStart");
  const btnPause = document.getElementById("btnPause");
  const btnStop = document.getElementById("btnStop");
  const btnOldCompPower = document.getElementById("btnOldCompPower");

  let ws = null;
  let lastMessageAt = 0;
  let reconnectTimer = null;
  let oldCompPowerOn = false;

  function formatTime(totalSeconds) {
    const mins = Math.floor(totalSeconds / 60);
    const secs = totalSeconds % 60;
    return `${String(mins).padStart(2, "0")}:${String(secs).padStart(2, "0")}`;
  }

  function setConnectionState(state) {
    connBadge.className = "badge";
    if (state === "online") {
      connBadge.classList.add("badge-online");
      connBadge.textContent = "Pripojené";
    } else if (state === "connecting") {
      connBadge.classList.add("badge-connecting");
      connBadge.textContent = "Pripájanie...";
    } else {
      connBadge.classList.add("badge-offline");
      connBadge.textContent = "Odpojené";
    }
  }

  function setSessionStatus(status) {
    sessionBadge.textContent = status;
    sessionBadge.className = "badge";
    if (status === "RUNNING") {
      sessionBadge.classList.add("badge-running");
    } else if (status === "PAUSED") {
      sessionBadge.classList.add("badge-paused");
    } else {
      sessionBadge.classList.add("badge-idle");
    }
  }

  function setOldCompPowerUi(isOn) {
    oldCompPowerOn = Boolean(isOn);
    btnOldCompPower.setAttribute("aria-pressed", String(oldCompPowerOn));
    btnOldCompPower.classList.toggle("is-on", oldCompPowerOn);
    btnOldCompPower.textContent = oldCompPowerOn
      ? "Pôvodný displej (AK070A): ZAPNUTÝ"
      : "Pôvodný displej (AK070A): VYPNUTÝ";
  }

  function updateTelemetry(data) {
    rpmValue.textContent = String(data.rpm ?? 0);
    speedValue.textContent = Number(data.speedKmh ?? 0).toFixed(1);
    timeValue.textContent = formatTime(Number(data.elapsedSec ?? 0));
    distanceValue.textContent = Number(data.distanceKm ?? 0).toFixed(2);
    const heartRateBpm = Number(data.heartRateBpm ?? 0);
    const heartRateConnected = Boolean(data.heartRateConnected);
    heartRateValue.textContent = heartRateConnected && heartRateBpm > 0
      ? String(heartRateBpm)
      : "--";
    heartRateUnit.textContent = heartRateConnected
      ? "bpm"
      : "bpm - nesnimane";
    setSessionStatus(data.status || "IDLE");
    setOldCompPowerUi(data.oldCompPower);
  }

  function sendCmd(cmd) {
    if (ws && ws.readyState === WebSocket.OPEN) {
      ws.send(JSON.stringify({ cmd }));
    }
  }

  function scheduleReconnect() {
    if (reconnectTimer !== null) {
      return;
    }
    reconnectTimer = window.setTimeout(() => {
      reconnectTimer = null;
      connect();
    }, RECONNECT_DELAY_MS);
  }

  function connect() {
    if (ws && (ws.readyState === WebSocket.OPEN || ws.readyState === WebSocket.CONNECTING)) {
      return;
    }

    setConnectionState("connecting");
    const proto = window.location.protocol === "https:" ? "wss" : "ws";
    ws = new WebSocket(`${proto}://${window.location.host}/ws`);

    ws.addEventListener("open", () => {
      lastMessageAt = Date.now();
      setConnectionState("online");
    });

    ws.addEventListener("message", (event) => {
      lastMessageAt = Date.now();
      try {
        const msg = JSON.parse(event.data);
        if (msg.type === "telemetry") {
          updateTelemetry(msg);
        }
      } catch (_err) {
        // Ignore malformed server frame
      }
    });

    ws.addEventListener("close", () => {
      setConnectionState("offline");
      scheduleReconnect();
    });

    ws.addEventListener("error", () => {
      if (ws) {
        ws.close();
      }
    });
  }

  window.setInterval(() => {
    if (!ws || ws.readyState !== WebSocket.OPEN) {
      return;
    }
    if (Date.now() - lastMessageAt > WS_TIMEOUT_MS) {
      setConnectionState("offline");
      ws.close();
      return;
    }
    sendCmd("PING");
  }, PING_INTERVAL_MS);

  btnStart.addEventListener("click", () => sendCmd("SESSION_START"));
  btnPause.addEventListener("click", () => sendCmd("SESSION_PAUSE"));
  btnStop.addEventListener("click", () => sendCmd("SESSION_STOP"));
  btnOldCompPower.addEventListener("click", () => {
    sendCmd(oldCompPowerOn ? "OLD_COMP_POWER_OFF" : "OLD_COMP_POWER_ON");
  });

  connect();
})();
