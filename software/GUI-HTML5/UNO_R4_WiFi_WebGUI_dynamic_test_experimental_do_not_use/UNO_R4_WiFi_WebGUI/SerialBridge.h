#pragma once
#include <Arduino.h>

// Web Serial compatibility layer for pages served by the UNO R4 WiFi.
// Browser writes are posted to /send; PC-to-browser data is polled from /receive.
const char PAGE_BRIDGE_JS[] PROGMEM = R"GUIBRIDGE((() => {
    "use strict";

    const POLL_INTERVAL_MS = 75;
    let readController = null;
    let receivePolling = false;
    let receivePollActive = false;
    let portIsOpen = false;
    // Versions and sensor values are stored in the browser, so they survive page changes.
    const STORE_PREFIX = "ru_value_";
    const AXIS_FIELDS = {
        1: ["pos", "temp", "load", "mpu"],
        2: ["pos1", "pos2", "temp1", "temp2", "load"],
        3: ["pos", "temp", "load"],
        4: ["pos", "temp", "load", "mpu"],
        5: ["pos", "temp", "load"],
        6: ["pos", "temp", "load", "mpu"]
    };
    const CHAMBER = {
        "CHAMBER TEMP:": ["chamber-temp", " °C"],
        "CHAMBER HUM:": ["chamber-hum", " %"],
        "CHAMBER PRESS:": ["chamber-press", " hPa"],
        "CHAMBER CONTROLER TEMP:": ["chamber-controller-temp", " °C"]
    };
    const lineDecoder = new TextDecoder();
    let lineBuffer = "";

    function show(id, text) {
        const element = document.getElementById(id);
        if (element) element.textContent = text;
    }

    function save(id, text) {
        try { localStorage.setItem(STORE_PREFIX + id, text); } catch (error) { console.warn(error); }
        show(id, text);
    }

    function restoreAll() {
        try {
            for (let i = 0; i < localStorage.length; i++) {
                const key = localStorage.key(i);
                if (key.startsWith(STORE_PREFIX)) show(key.slice(STORE_PREFIX.length), localStorage.getItem(key));
            }
        } catch (error) { console.warn(error); }
    }

    function handleLine(line) {
        let match = line.match(/^version(HTML|Robotcode)\s+(.+)$/i);
        if (match) {
            if (match[1].toLowerCase() === "html") save("html-version", `Html webseite version ${match[2]}`);
            else save("robot-version", `Robot firmware version ${match[2]}`);
            return;
        }
        for (const [prefix, [id, unit]] of Object.entries(CHAMBER)) {
            if (line.startsWith(prefix)) {
                save(id, line.slice(prefix.length).trim() + unit);
                return;
            }
        }
        if (line.startsWith("AXIS:")) {
            const parts = line.slice(5).split(",").map(part => part.trim());
            const fields = AXIS_FIELDS[parts[0]];
            if (fields) fields.forEach((field, i) => save(`a${parts[0]}-${field}`, parts[i + 1] || "-"));
        }
    }

    function processIncoming(bytes) {
        lineBuffer += lineDecoder.decode(bytes, { stream: true });
        const lines = lineBuffer.split("\n");
        lineBuffer = lines.pop();
        lines.forEach(line => handleLine(line.trim()));
    }

    document.addEventListener("DOMContentLoaded", restoreAll);
    window.addEventListener("pageshow", restoreAll);
    window.addEventListener("storage", restoreAll); // other open tabs

    async function sendChunk(chunk) {
        let payload;
        if (typeof chunk === "string") {
            payload = chunk;
        } else if (chunk instanceof ArrayBuffer) {
            payload = new Uint8Array(chunk);
        } else if (ArrayBuffer.isView(chunk)) {
            payload = chunk;
        } else {
            payload = String(chunk ?? "");
        }

        const response = await fetch("/send", {
            method: "POST",
            headers: { "Content-Type": "application/octet-stream" },
            body: payload,
            cache: "no-store"
        });

        if (!response.ok) {
            const detail = await response.text().catch(() => "");
            throw new Error(`UNO R4 send failed (${response.status}): ${detail}`);
        }

        return response.text();
    }

    async function pollReceive() {
        if (!receivePollActive || receivePolling) return;
        receivePolling = true;

        try {
            const response = await fetch("/receive", {
                method: "GET",
                cache: "no-store"
            });

            if (!response.ok) {
                throw new Error(`Receive endpoint returned HTTP ${response.status}`);
            }

            const dropped = Number(response.headers.get("X-RX-Dropped") || 0);
            if (dropped > 0) {
                console.warn(`UNO R4 serial bridge dropped ${dropped} incoming byte(s).`);
            }

            const bytes = new Uint8Array(await response.arrayBuffer());
            if (bytes.length > 0) processIncoming(bytes);
            if (bytes.length > 0 && readController && portIsOpen) {
                readController.enqueue(bytes);
            }
        } catch (error) {
            if (receivePollActive) {
                console.warn("UNO R4 serial receive poll failed:", error);
            }
        } finally {
            receivePolling = false;
            if (receivePollActive) {
                setTimeout(pollReceive, POLL_INTERVAL_MS);
            }
        }
    }

    const readable = new ReadableStream({
        start(controller) {
            readController = controller;
        },
        cancel() {
            readController = null;
        }
    });

    const fakePort = {
        readable,
        writable: new WritableStream({
            write(chunk) {
                return sendChunk(chunk);
            }
        }),
        async open() {
            if (portIsOpen) return;
            portIsOpen = true;
        },
        async close() {
            portIsOpen = false;
        }
    };

    const serialShim = {
        async requestPort() { return fakePort; },
        async getPorts() { return portIsOpen ? [fakePort] : []; }
    };

    try {
        Object.defineProperty(navigator, "serial", {
            configurable: true,
            enumerable: true,
            value: serialShim
        });
    } catch (error) {
        console.error("Could not install UNO R4 Wi-Fi serial bridge:", error);
    }

    window.serialBridgeSend = sendChunk;

    // Receive passively on every page, without a Connect click.
    receivePollActive = true;
    pollReceive();
})();
)GUIBRIDGE";
