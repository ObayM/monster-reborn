// Runs the emscripten runtime off the page thread. Game files are a MEMFS tree under /game:
// small files are fetched up front, big read-only data (Mege, Audio) is read lazily with
// synchronous range requests, which browsers only allow in workers. Files the game writes
// (save, registry, deck) are mirrored to IndexedDB.
import createYgo from './ygo.js';
import { dbGetAll, dbPut, dbDelete } from './savedb.js';

const GAME_URL = new URL('game/', import.meta.url).href;
const CHUNK = 1 << 20, WHOLE_MAX = 6 << 20, CACHE_MAX = 192 << 20;
const isLazy = (p) => p === 'Mege.dat' || p.startsWith('Mege/') || p.startsWith('Audio/');

const cache = new Map();   // "url|chunk" -> Uint8Array, in LRU order
let cached = 0;
function rangeGet(url, start, end, whole) {
  const x = new XMLHttpRequest();
  x.open('GET', url, false);
  x.responseType = 'arraybuffer';
  if (!whole) x.setRequestHeader('Range', `bytes=${start}-${end - 1}`);   // whole files stay cacheable (and match the page's prefetch)
  x.send();
  if (x.status === 206) return new Uint8Array(x.response);
  if (x.status === 200) return new Uint8Array(x.response).slice(start, end);
  throw new Error(`${url}: HTTP ${x.status}`);
}
// big files (Mege.dat) are mostly read front to back, so a second worker fetches the next few chunks
// while the game works on the current one; this thread only blocks when a chunk hasn't arrived yet
const AHEAD = 4;
const fetcher = new Worker(new URL('fetcher.js', import.meta.url));
const inflight = new Map();   // "url|chunk" -> SharedArrayBuffer the fetcher is filling
function ask(r, i) {
  const key = r.url + '|' + i, start = i * CHUNK, end = Math.min(r.size, start + CHUNK);
  if (start >= end || cache.has(key) || inflight.has(key)) return;
  const sab = new SharedArrayBuffer(8 + end - start);
  inflight.set(key, sab);
  if (r.parts) fetcher.postMessage({ url: r.parts + String(i).padStart(4, '0') + '.bin', start, end, whole: true, sab });
  else fetcher.postMessage({ url: r.url, start, end, sab });
}
function chunk(r, i) {
  const key = r.url + '|' + i;
  let c = cache.get(key);
  if (c) { cache.delete(key); cache.set(key, c); return c; }
  if (r.size <= WHOLE_MAX) c = rangeGet(r.url, 0, r.size, true);
  else {
    ask(r, i);
    if (i === 0 || cache.has(r.url + '|' + (i - 1))) for (let k = 1; k <= AHEAD; k++) ask(r, i + k);
    const sab = inflight.get(key), st = new Int32Array(sab, 0, 2);
    Atomics.wait(st, 0, 0);
    inflight.delete(key);
    c = st[0] === 1 ? new Uint8Array(sab, 8, st[1]) : rangeGet(r.url, i * CHUNK, Math.min(r.size, (i + 1) * CHUNK), false);
  }
  cache.set(key, c); cached += c.length;
  for (const [k, v] of cache) { if (cached <= CACHE_MAX) break; cache.delete(k); cached -= v.length; }
  return c;
}

// folders of small files, each served glued together as one file (see deploy.sh) and fetched in the
// background a little after start, so the card list and deck editor don't wait on a request per card
const PACKS = ['Mege/mini/', 'Mege/y/list/'], PACK_AFTER_MS = 15000;
const packs = new Map();   // folder -> { url, size, sab, data, failed }
function packRequest(p) {
  if (p.sab) return;
  p.sab = new SharedArrayBuffer(8 + p.size);
  fetcher.postMessage({ url: p.url, start: 0, end: p.size, whole: true, sab: p.sab });
}
function packData(p) {
  if (p.data || p.failed) return p.data;
  packRequest(p);
  const st = new Int32Array(p.sab, 0, 2);
  Atomics.wait(st, 0, 0);
  if (st[0] === 1) p.data = new Uint8Array(p.sab, 8, st[1]); else p.failed = true;
  return p.data;
}

let M, FS, lastSaved = new Map();
function remoteRead(stream, buffer, offset, length, position) {
  const r = stream.node.remote;
  if (position >= r.size) return 0;
  const n = Math.min(length, r.size - position);
  const pack = r.pack && packData(r.pack);
  if (pack) { buffer.set(pack.subarray(r.off + position, r.off + position + n), offset); return n; }
  for (let done = 0; done < n;) {
    const cs = r.size <= WHOLE_MAX ? r.size : CHUNK;
    const p = position + done, ci = Math.floor(p / cs), co = p - ci * cs;
    const c = chunk(r, ci), take = Math.min(n - done, c.length - co);
    buffer.set(c.subarray(co, co + take), offset + done);
    done += take;
  }
  return n;
}
function mkdirs(path) {
  let cur = '';
  for (const part of path.split('/').slice(0, -1)) {
    cur += '/' + part;
    try { FS.mkdir(cur); } catch (e) { /* exists */ }
  }
}
function addRemote({ path, size, pack, off }) {
  const full = '/game/' + path; mkdirs(full);
  const slash = full.lastIndexOf('/');
  const node = FS.createFile(full.slice(0, slash), full.slice(slash + 1), {}, true, false);
  node.remote = { url: GAME_URL + path.split('/').map(encodeURIComponent).join('/'), size, pack, off };
  if (path === 'Mege.dat') node.remote.parts = GAME_URL + 'Mege.dat.parts/';   // CHUNK-sized pieces, see deploy.sh
  Object.defineProperty(node, 'usedBytes', { get() { return size; }, configurable: true });
  node.stream_ops = Object.assign({}, node.stream_ops, {
    read: remoteRead,
    write() { throw new FS.ErrnoError(63); },
  });
}
function writeFile(path, data) { const full = '/game/' + path; mkdirs(full); FS.writeFile(full, data); }

// game-written files: anything outside the lazy data that differs from what we started with
function walk(dir, rel, out) {
  for (const name of FS.readdir(dir)) {
    if (name === '.' || name === '..') continue;
    const r = rel ? rel + '/' + name : name;
    if (!rel && (name === 'Mege' || name === 'Audio')) continue;
    const st = FS.stat(dir + '/' + name);
    if (FS.isDir(st.mode)) walk(dir + '/' + name, r, out);
    else if (st.size < (1 << 20) && !FS.lookupPath(dir + '/' + name).node.remote) out.push(r);
  }
}
const same = (a, b) => a && b && a.length === b.length && a.every((v, i) => v === b[i]);
async function syncSaves() {
  if (!FS) return;
  const files = []; walk('/game', '', files);
  for (const p of files) {
    let data; try { data = FS.readFile('/game/' + p); } catch (e) { continue; }
    if (same(data, lastSaved.get(p))) continue;
    lastSaved.set(p, data);
    await dbPut(p, data);
  }
  // drop stored copies of files the game has deleted (only on "no such file", errno 44)
  for (const p of [...lastSaved.keys()]) {
    try { FS.stat('/game/' + p); } catch (e) {
      if (e.errno !== 44) continue;
      await dbDelete(p);
      lastSaved.delete(p);
    }
  }
}

async function start(opts) {
  const list = (await (await fetch(GAME_URL + 'files.txt')).text()).trim().split('\n').map((l) => {
    const t = l.indexOf('\t'); return { size: +l.slice(0, t), path: l.slice(t + 1) };
  });
  for (const f of list) {
    const dir = PACKS.find((d) => f.path.startsWith(d));
    if (!dir) continue;
    if (!packs.has(dir)) packs.set(dir, { url: GAME_URL + 'packs/' + dir.slice(0, -1).replace(/\//g, '_') + '.bin', size: 0 });
    f.pack = packs.get(dir); f.off = f.pack.size; f.pack.size += f.size;
  }
  const eager = list.filter((f) => !isLazy(f.path));
  const fetched = await Promise.all(eager.map(async (f) => {
    const res = await fetch(GAME_URL + f.path.split('/').map(encodeURIComponent).join('/'));
    if (!res.ok) throw new Error(`${f.path}: HTTP ${res.status}`);
    return new Uint8Array(await res.arrayBuffer());
  }));
  const saved = await dbGetAll();
  postMessage({ type: 'status', text: 'Starting' });
  const args = ['/game'];
  if (opts.fast) args.push('--', '-speedy');
  await createYgo({
    arguments: args,
    print: (s) => console.log(s),
    printErr: (s) => console.log(s),
    preRun: [(mod) => {
      M = mod; FS = mod.FS;
      for (const kv of (opts.env || '').split(',').filter(Boolean)) { const i = kv.indexOf('='); mod.ENV[kv.slice(0, i)] = kv.slice(i + 1); }
      FS.mkdir('/game');
      list.forEach((f) => { if (isLazy(f.path)) addRemote(f); });
      eager.forEach((f, i) => writeFile(f.path, fetched[i]));
      for (const [p, data] of saved) writeFile(p, data);
      if (opts.deck) {
        const d = eager.findIndex((f) => f.path === 'Here are some Decks/' + opts.deck);
        if (d >= 0) writeFile('deck.ydc', fetched[d]);
      }
      const files = []; walk('/game', '', files);
      for (const p of files) lastSaved.set(p, FS.readFile('/game/' + p));
    }],
    onShm: (addr) => postMessage({ type: 'shm', addr, buffer: M.HEAPU8.buffer }),
    onExit: (code) => { syncSaves().finally(() => postMessage({ type: 'exit', code })); },
    onAbort: (what) => postMessage({ type: 'error', text: String(what) }),
  });
  setInterval(() => syncSaves().catch((e) => console.log('save sync failed', e)), 3000);
  setTimeout(() => packs.forEach(packRequest), PACK_AFTER_MS);
}

onmessage = (e) => {
  if (e.data.type === 'start') start(e.data).catch((err) => postMessage({ type: 'error', text: String(err && err.stack || err) }));
  else if (e.data.type === 'sync') syncSaves().then(() => postMessage({ type: 'synced' }));
};
