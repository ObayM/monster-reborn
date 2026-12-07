import { dbGetAll, dbReplaceAll, dbClear, dbPut } from './savedb.js';

const $ = (id) => document.getElementById(id);
const W = 800, H = 600, PIX = 81952;
const canvas = $('screen'), ctx = canvas.getContext('2d', { alpha: false });
const img = ctx.createImageData(W, H), out32 = new Uint32Array(img.data.buffer);
let worker, shm = null, u32, i32, px, rightNext = false;

const opts = (() => { try { return JSON.parse(localStorage.getItem('ygo-opts')) || {}; } catch (e) { return {}; } })();
$('fast').checked = !!opts.fast;

fetch('game/files.txt').then((r) => r.text()).then((t) => {
  const decks = t.split('\n').map((l) => l.split('\t')[1]).filter((p) => p && /^Here are some Decks\/.*\.ydc$/i.test(p))
    .map((p) => p.slice(20)).sort();
  for (const d of decks) {
    const o = document.createElement('option');
    o.value = d; o.textContent = d.replace(/\.ydc$/i, '').replace(/_/g, ' ');
    $('deck').append(o);
  }
}).catch(() => {});

function setStatus(t) { $('status').textContent = t; }
if (!self.crossOriginIsolated) setStatus('This page needs cross-origin isolation (COOP/COEP headers) to run.');

$('play').onclick = async () => {
  if (!self.crossOriginIsolated) return;
  const o = { fast: $('fast').checked, deck: $('deck').value };
  try { localStorage.setItem('ygo-opts', JSON.stringify({ fast: o.fast })); } catch (e) {}
  $('play').disabled = true;
  setStatus('Downloading game data…');
  const audio = new AudioContext({ sampleRate: 44100, latencyHint: 'interactive' });
  await audio.audioWorklet.addModule('audio.js');
  worker = new Worker('game-worker.js', { type: 'module' });
  worker.onmessage = (e) => {
    const m = e.data;
    if (m.type === 'status') setStatus(m.text + '…');
    else if (m.type === 'shm') {
      shm = m.addr; u32 = new Uint32Array(m.buffer); i32 = new Int32Array(m.buffer);
      px = new Uint32Array(m.buffer, shm + PIX, W * H);
      const node = new AudioWorkletNode(audio, 'ygo-audio', { outputChannelCount: [2], processorOptions: { buffer: m.buffer, addr: shm } });
      node.connect(audio.destination);
      document.body.classList.add('playing');
      canvas.focus({ preventScroll: true });
      requestAnimationFrame(frame);
    } else if (m.type === 'exit') { setStatus('The game has closed. Reload the page to play again.'); document.body.classList.remove('playing'); }
    else if (m.type === 'error') { setStatus('Something went wrong: ' + m.text); document.body.classList.remove('playing'); console.error(m.text); }
  };
  // ?env=YGO_X=1,YGO_Y=2 for debugging, on this machine only: some settings overwrite game files, so a link must not set them
  const local = ['localhost', '127.0.0.1', '[::1]'].includes(location.hostname);
  worker.postMessage({ type: 'start', ...o, env: local ? new URLSearchParams(location.search).get('env') : null });
  prefetch();
  audio.resume();
};

// warm the HTTP cache with the files the game reads while booting, in parallel; the worker reads
// them one at a time with blocking requests, so this saves most of the first start's waiting
async function prefetch() {
  try {
    const list = (await (await fetch('game/boot.txt')).text()).split('\n').filter(Boolean);
    let next = 0;
    const one = async () => { while (next < list.length) { const p = list[next++]; await fetch('game/' + p.split('/').map(encodeURIComponent).join('/')).then((r) => r.arrayBuffer()).catch(() => {}); } };
    await Promise.all([one(), one(), one(), one(), one(), one()]);
  } catch (e) {}
}

let seen = -1;
self.ygoStats = { shown: 0 };
function frame() {
  const seq = Atomics.load(u32, (shm + 4) >> 2);
  if (seq !== seen) {
    seen = seq; self.ygoStats.shown++; self.ygoStats.seq = seq;
    out32.set(px);   // the core writes RGBA already
    ctx.putImageData(img, 0, 0);
  }
  canvas.style.cursor = u32[(shm + 8) >> 2] ? 'default' : 'none';
  self.ygoStats.audio = [u32[(shm + 16408) >> 2], u32[(shm + 16412) >> 2]];   // frames written by the game, played
  requestAnimationFrame(frame);
}

function push(type, a, b, c) {
  if (!shm) return;
  const head = Atomics.load(u32, (shm + 16) >> 2), tail = Atomics.load(u32, (shm + 20) >> 2);
  const used = (tail - head) >>> 0;
  if (used >= 1024 || (type === 1 && used >= 960)) return;
  const e = (shm + 24 + (tail % 1024) * 16) >> 2;
  i32[e] = type; i32[e + 1] = a; i32[e + 2] = b; i32[e + 3] = c;
  Atomics.store(u32, (shm + 20) >> 2, (tail + 1) >>> 0);
}
function pos(e) {
  const r = canvas.getBoundingClientRect();
  return [Math.max(0, Math.min(W - 1, Math.round((e.clientX - r.left) * W / r.width))),
          Math.max(0, Math.min(H - 1, Math.round((e.clientY - r.top) * H / r.height)))];
}
const btnOf = (e) => (e.pointerType !== 'mouse' && rightNext) ? 1 : e.button === 2 ? 1 : e.button === 1 ? 2 : 0;
const downBtn = new Map();
canvas.addEventListener('pointerdown', (e) => {
  e.preventDefault(); canvas.focus({ preventScroll: true }); canvas.setPointerCapture(e.pointerId);
  const [x, y] = pos(e), b = btnOf(e);
  downBtn.set(e.pointerId, b);
  push(1, x, y, 0); push(2, b, 1, (y << 16) | x);
});
canvas.addEventListener('pointermove', (e) => { const [x, y] = pos(e); push(1, x, y, 0); });
const up = (e) => {
  if (!downBtn.has(e.pointerId)) return;
  const [x, y] = pos(e), b = downBtn.get(e.pointerId);
  downBtn.delete(e.pointerId);
  push(1, x, y, 0); push(2, b, 0, (y << 16) | x);
  if (b === 1 && e.pointerType !== 'mouse') { rightNext = false; $('rclick').classList.remove('on'); }
};
canvas.addEventListener('pointerup', up);
canvas.addEventListener('pointercancel', up);
canvas.addEventListener('contextmenu', (e) => e.preventDefault());

const VK = { Enter: 0x0d, NumpadEnter: 0x0d, Escape: 0x1b, Space: 0x20, Backspace: 0x08, Tab: 0x09, ArrowLeft: 0x25, ArrowUp: 0x26,
  ArrowRight: 0x27, ArrowDown: 0x28, ShiftLeft: 0x10, ShiftRight: 0x10, ControlLeft: 0x11, ControlRight: 0x11, AltLeft: 0x12,
  AltRight: 0x12, Delete: 0x2e, Insert: 0x2d, Home: 0x24, End: 0x23, PageUp: 0x21, PageDown: 0x22, Minus: 0xbd, Period: 0xbe,
  Comma: 0xbc, Equal: 0xbb, Numpad0: 0x60 };
function vk(code) {
  let m;
  if ((m = /^Key([A-Z])$/.exec(code))) return m[1].charCodeAt(0);
  if ((m = /^Digit(\d)$/.exec(code))) return 0x30 + +m[1];
  if ((m = /^Numpad([1-9])$/.exec(code))) return 0x60 + +m[1];
  if ((m = /^F(\d+)$/.exec(code)) && +m[1] <= 12) return 0x6f + +m[1];
  return VK[code] || 0;
}
// Let toolbar buttons keep their browser shortcuts. A release must still reach the game
// when Tab or a click moved focus after the corresponding press.
const gameKeysDown = new Set();
for (const t of ['keydown', 'keyup']) addEventListener(t, (e) => {
  if (!shm || !document.body.classList.contains('playing') || e.code === 'F11') return;
  const k = vk(e.code);
  if (!k) return;
  const down = t === 'keydown';
  if (down) {
    // Keep button activation and focus navigation native without swallowing game controls.
    const toolbar = e.target instanceof Element && e.target.closest('#bar');
    const toolbarKey = e.code === 'Enter' || e.code === 'NumpadEnter' || e.code === 'Space' || e.code === 'Tab';
    if ((e.target !== canvas && (!toolbar || toolbarKey)) || e.repeat) return;
    gameKeysDown.add(e.code);
  } else if (!gameKeysDown.delete(e.code)) return;
  // Forward Tab as before, but also let it move focus between the game and toolbar.
  if (e.code !== 'Tab') e.preventDefault();
  push(3, k, down ? 1 : 0, 0);
});

// store the save as soon as the page is hidden or closed, without waiting for the worker's timer
const flush = () => { if (worker) worker.postMessage({ type: 'sync' }); };
addEventListener('pagehide', flush);
document.addEventListener('visibilitychange', () => { if (document.visibilityState === 'hidden') flush(); });

$('full').onclick = (e) => {
  if (e.detail) canvas.focus({ preventScroll: true });   // a mouse click hands the keyboard back to the game; Enter/Space keep focus on the button
  const el = document.documentElement;
  if (document.fullscreenElement || document.webkitFullscreenElement) (document.exitFullscreen || document.webkitExitFullscreen).call(document);
  else (el.requestFullscreen || el.webkitRequestFullscreen).call(el);
};
$('rclick').onclick = (e) => { if (e.detail) canvas.focus({ preventScroll: true }); rightNext = !rightNext; $('rclick').classList.toggle('on', rightNext); };

const b64 = (u8) => { let s = ''; for (let i = 0; i < u8.length; i += 0x8000) s += String.fromCharCode.apply(null, u8.subarray(i, i + 0x8000)); return btoa(s); };
const unb64 = (s) => Uint8Array.from(atob(s), (c) => c.charCodeAt(0));
$('export').onclick = async () => {
  if (worker && shm) await new Promise((res) => { const h = (e) => { if (e.data.type === 'synced') { worker.removeEventListener('message', h); res(); } }; worker.addEventListener('message', h); worker.postMessage({ type: 'sync' }); });
  const files = Object.fromEntries((await dbGetAll()).map(([p, d]) => [p, b64(d)]));
  if (!Object.keys(files).length) { setStatus('No save yet. Play a bit first.'); return; }
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([JSON.stringify({ game: 'monster-reborn', version: 1, files })], { type: 'application/json' }));
  a.download = `legend-reborn-save-${new Date().toISOString().slice(0, 10)}.json`;
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 1000);
};
$('import').onclick = () => $('importfile').click();
$('importfile').onchange = async (e) => {
  const f = e.target.files[0]; if (!f) return;
  try {
    const j = JSON.parse(await f.text());
    if (j.game !== 'monster-reborn' || !j.files) throw new Error('not a save file from this page');
    if (!confirm('Replace your current save with this one?')) return;
    if (worker) worker.terminate();
    await dbReplaceAll(Object.entries(j.files).map(([p, d]) => [p, unb64(d)]));
    location.reload();
  } catch (err) { setStatus('Could not import: ' + err.message); }
};
// The game only accepts a system.dat whose first block matches the registry's flcrc value, so
// alongside the unlocker save write the flcrc it expects: its first block plus the game's checksum
const SAVE = '_drive_c/Yu-Gi-Oh! Power of Chaos Common/system.dat';
const REGKEY = 'HKLM\\SOFTWARE\\KONAMI\\Yu-Gi-Oh! Power Of Chaos\\system';
const hex = (u8) => Array.from(u8, (b) => b.toString(16).padStart(2, '0')).join('');
function flcrcFor(sys) {
  const out = sys.slice(0, 13), sum = [0x7d, 0x13, 0x8a, 0xbb];
  for (let i = 4; i < 8; i++) sum[i % 4] += out[i];
  for (let i = 0; i < 4; i++) out[i] = -sum[i] & 0xff;
  return out;
}
$('unlock').onclick = async () => {
  if (!confirm('Replace your save with one that has every card unlocked? Export it first if you want to keep it.')) return;
  try {
    const res = await fetch('game/All%20Cards%20-%20UNLOCKER/system.dat');
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const sys = new Uint8Array(await res.arrayBuffer());
    const saved = new Map(await dbGetAll());
    const reg = saved.has('registry.txt') ? new TextDecoder().decode(saved.get('registry.txt')) : '';
    const lines = reg.split('\n').filter((l) => l && !/\tflcrc\t/i.test(l));
    if (!lines.some((l) => /\tCommonDir\t/i.test(l))) lines.push(`${REGKEY}\tCommonDir\t1\t${hex(new TextEncoder().encode('C:\\Yu-Gi-Oh! Power of Chaos Common'))}`);
    lines.push(`${REGKEY}\tflcrc\t3\t${hex(flcrcFor(sys))}`);
    await dbPut('registry.txt', new TextEncoder().encode(lines.join('\n') + '\n'));
    await dbPut(SAVE, sys);
    setStatus('Every card is unlocked. Press Play.');
  } catch (err) { setStatus('Could not unlock: ' + err.message); }
};
$('reset').onclick = async () => {
  if (!confirm('Delete your save and start over? Export it first if you want to keep it.')) return;
  if (worker) worker.terminate();
  await dbClear();
  location.reload();
};
