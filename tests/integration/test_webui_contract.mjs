import assert from "node:assert/strict";
import fs from "node:fs";
import path from "node:path";
import vm from "node:vm";

const ROOT = process.cwd();
const DATA_DIR = path.join(ROOT, "src", "firmware", "data");
const INCLUDE_DIR = path.join(ROOT, "src", "firmware", "include");

function readUtf8(filePath) {
  assert.ok(fs.existsSync(filePath), `Missing file: ${filePath}`);
  return fs.readFileSync(filePath, "utf8");
}

// 1. Verify HTML contains required telemetry and control IDs
const html = readUtf8(path.join(DATA_DIR, "index.html"));
const requiredIds = [
  "connBadge",
  "sessionBadge",
  "rpmValue",
  "speedValue",
  "timeValue",
  "distanceValue",
  "btnStart",
  "btnPause",
  "btnStop",
];
for (const id of requiredIds) {
  assert.ok(html.includes(`id="${id}"`), `index.html missing id="${id}"`);
}
assert.ok(!html.includes("http://") && !html.includes("https://"), "index.html must work offline without external CDNs");

// 2. Verify CSS exists and enforces touch-friendly button height
const css = readUtf8(path.join(DATA_DIR, "style.css"));
assert.ok(css.includes("min-height: 56px"), "style.css must define touch-friendly min-height for buttons");

// 3. Verify app.js parses cleanly and implements API contract
const js = readUtf8(path.join(DATA_DIR, "app.js"));
new vm.Script(js, { filename: "app.js" });
assert.ok(js.includes("/ws"), "app.js must connect to /ws");
assert.ok(js.includes("WS_TIMEOUT_MS = 5000"), "app.js must enforce 5000 ms timeout");
for (const cmd of ["SESSION_START", "SESSION_PAUSE", "SESSION_STOP", "PING"]) {
  assert.ok(js.includes(`"${cmd}"`), `app.js missing command ${cmd}`);
}

// 4. Verify secrets hygiene
const secretsExample = readUtf8(path.join(INCLUDE_DIR, "secrets.example.h"));
assert.ok(secretsExample.includes("CHANGE_ME_MIN_12_CHARS"), "secrets.example.h must use placeholder password");
assert.ok(!fs.existsSync(path.join(INCLUDE_DIR, "secrets.h")), "secrets.h must not be committed/present in repo template");

const fwGitignore = readUtf8(path.join(ROOT, "src", "firmware", ".gitignore"));
assert.ok(fwGitignore.includes("include/secrets.h"), "firmware .gitignore must ignore include/secrets.h");

console.log("test_webui_contract: ALL CHECKS PASSED");
