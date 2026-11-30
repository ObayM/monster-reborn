// webcheck.mjs URL [SECONDS] [OUT.png]: opens the web build in headless Chromium, presses Play,
// clicks through the title screen and reports console output, frames shown and a screenshot.
// Env: PRE = page JS to run before Play, CLICKS = JSON [[seconds, x, y], ...] in game pixels,
// QUICK = no pause between press and release, TOUCH = tap with touch events instead,
// CHROME_FLAGS = extra Chromium switches, PROF = print a CPU profile of the busy workers (N = top N).
import { spawn } from 'node:child_process';
import { writeFileSync } from 'node:fs';

const [url, secs = '60', shot = 'webcheck.png'] = process.argv.slice(2);
const port = 9333;
const chrome = spawn('chromium', ['--headless=new', `--remote-debugging-port=${port}`, '--no-first-run', '--no-sandbox',
  '--autoplay-policy=no-user-gesture-required', '--window-size=1000,800', '--user-data-dir=/tmp/webcheck-profile',
  ...(process.env.CHROME_FLAGS ? process.env.CHROME_FLAGS.split(' ') : []), 'about:blank'],
  { stdio: 'ignore' });
for (const sig of ['SIGTERM', 'SIGINT']) process.on(sig, () => { chrome.kill(); process.exit(1); });
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let targets;
for (let i = 0; i < 50; i++) {
  try { targets = await (await fetch(`http://127.0.0.1:${port}/json`)).json(); break; } catch { await sleep(200); }
}
const page = targets.find((t) => t.type === 'page');
const ws = new WebSocket(page.webSocketDebuggerUrl);
await new Promise((r) => ws.addEventListener('open', r));
let id = 0; const pending = new Map(); const logs = [], workers = [];
ws.addEventListener('message', (e) => {
  const m = JSON.parse(e.data);
  if (m.id && pending.has(m.id)) { pending.get(m.id)(m); pending.delete(m.id); }
  else if (m.method === 'Runtime.consoleAPICalled') logs.push(m.params.args.map((a) => a.value ?? a.description).join(' '));
  else if (m.method === 'Runtime.exceptionThrown') logs.push('EXCEPTION ' + JSON.stringify(m.params.exceptionDetails).slice(0, 400));
  else if (m.method === 'Target.attachedToTarget') {   // workers log the game's output, so listen to them too
    logs.push('attached ' + m.params.targetInfo.type);
    const sid = m.params.sessionId;
    send('Runtime.enable', {}, sid);
    if (process.env.PROF && m.params.targetInfo.type === 'worker') {
      workers.push(sid);
      send('Profiler.enable', {}, sid).then(() => send('Profiler.setSamplingInterval', { interval: 500 }, sid)).then(() => send('Profiler.start', {}, sid));
    }
    send('Target.setAutoAttach', { autoAttach: true, waitForDebuggerOnStart: false, flatten: true }, sid);
  }
});
const send = (method, params = {}, sessionId) => new Promise((r) => { const i = ++id; pending.set(i, r); ws.send(JSON.stringify({ id: i, method, params, sessionId })); });
const evalJs = async (expr) => (await send('Runtime.evaluate', { expression: expr, awaitPromise: true, returnByValue: true })).result?.result?.value;
await send('Runtime.enable');
await send('Page.enable');
await send('Target.setAutoAttach', { autoAttach: true, waitForDebuggerOnStart: false, flatten: true });
if (process.env.TOUCH) await send('Emulation.setTouchEmulationEnabled', { enabled: true, maxTouchPoints: 5 });
await send('Page.navigate', { url });
await sleep(3000);
console.log('isolated:', await evalJs('self.crossOriginIsolated'), 'status:', await evalJs('document.getElementById("status").textContent'));
if (process.env.PRE) { await evalJs(process.env.PRE); await sleep(2000); console.log('after PRE:', await evalJs('document.getElementById("status").textContent')); }
await evalJs('document.getElementById("play").click()');
const t0 = Date.now();
const click = async (x, y) => {   // canvas coordinates in game pixels
  const r = JSON.parse(await evalJs('JSON.stringify(document.getElementById("screen").getBoundingClientRect())'));
  const px = r.left + x * r.width / 800, py = r.top + y * r.height / 600;
  if (process.env.TOUCH) {
    for (const type of ['touchStart', 'touchEnd']) await send('Input.dispatchTouchEvent', { type, touchPoints: type === 'touchEnd' ? [] : [{ x: px, y: py }] });
    return;
  }
  await send('Input.dispatchMouseEvent', { type: 'mouseMoved', x: px, y: py, pointerType: 'mouse' });
  for (const type of ['mousePressed', 'mouseReleased']) {
    await send('Input.dispatchMouseEvent', { type, x: px, y: py, button: 'left', clickCount: 1, pointerType: 'mouse' });
    if (type === 'mousePressed' && !process.env.QUICK) await sleep(150);
  }
};
let lastSeq = 0;
while (Date.now() - t0 < +secs * 1000) {
  await sleep(5000);
  const st = await evalJs(`(() => { const s = document.getElementById("status").textContent; const p = document.body.classList.contains("playing"); return s + " | playing=" + p + " | " + JSON.stringify(self.ygoStats); })()`);
  console.log(`${((Date.now() - t0) / 1000).toFixed(0)}s ${st}`);
  if (process.env.CLICKS) for (const [at, x, y] of JSON.parse(process.env.CLICKS)) if (Date.now() - t0 >= at * 1000 && Date.now() - t0 < at * 1000 + 5000) await click(x, y);
}
console.log('saved files:', await evalJs(`new Promise((res) => { const r = indexedDB.open('monster-reborn', 1);
  r.onupgradeneeded = () => r.result.createObjectStore('files');
  r.onsuccess = () => { const q = r.result.transaction('files').objectStore('files').getAllKeys(); q.onsuccess = () => res(JSON.stringify(q.result)); };
  r.onerror = () => res('error'); })`));
for (const sid of workers) {   // PROF=1: self time per function on each busy worker (the game thread is one)
  const p = (await send('Profiler.stop', {}, sid)).result?.profile;
  if (!p) continue;
  const self = new Map(); let total = 0;
  for (const n of p.nodes) { const k = n.callFrame.functionName || '(anon)'; self.set(k, (self.get(k) || 0) + n.hitCount); total += n.hitCount; }
  const idle = (self.get('(idle)') || 0) + (self.get('(program)') || 0);
  if (total - idle < 200) continue;
  console.log(`--- worker profile: ${total} samples, ${total - idle} busy ---`);
  for (const [k, n] of [...self].sort((a, b) => b[1] - a[1]).slice(0, +process.env.PROF > 1 ? +process.env.PROF : 25)) console.log(`${(100 * n / total).toFixed(2).padStart(6)}%  ${k}`);
}
const png = await send('Page.captureScreenshot', { format: 'png' });
writeFileSync(shot, Buffer.from(png.result.data, 'base64'));
const keep = +(process.env.LOGS || 40);
console.log(`--- console (last ${keep}) ---\n` + logs.slice(-keep).join('\n'));
chrome.kill();
process.exit(0);
