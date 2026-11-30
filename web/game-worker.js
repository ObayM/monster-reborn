// Runs the emscripten runtime off the page thread. Game files are a MEMFS tree under /game:
// small files are fetched up front, big read-only data (Mege, Audio) is read lazily with
// synchronous range requests, which browsers only allow in workers. Files the game writes
// (save, registry, deck) are mirrored to IndexedDB.
import createYgo from './ygo.js';
import { dbGetAll, dbPut } from './savedb.js';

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
function chunk(r, i) {
  const key = r.url + '|' + i;
  let c = cache.get(key);
  if (c) { cache.delete(key); cache.set(key, c); return c; }
  const whole = r.size <= WHOLE_MAX, start = whole ? 0 : i * CHUNK, end = whole ? r.size : Math.min(r.size, start + CHUNK);
  c = rangeGet(r.url, start, end, whole);
  cache.set(key, c); cached += c.length;
  for (const [k, v] of cache) { if (cached <= CACHE_MAX) break; cache.delete(k); cached -= v.length; }
  return c;
}

let M, FS, lastSaved = new Map();
function remoteRead(stream, buffer, offset, length, position) {
  const r = stream.node.remote;
  if (position >= r.size) return 0;
  const n = Math.min(length, r.size - position);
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
function addRemote(path, size) {
  const full = '/game/' + path; mkdirs(full);
  const slash = full.lastIndexOf('/');
  const node = FS.createFile(full.slice(0, slash), full.slice(slash + 1), {}, true, false);
  node.remote = { url: GAME_URL + path.split('/').map(encodeURIComponent).join('/'), size };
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
}

async function start(opts) {
  const list = (await (await fetch(GAME_URL + 'files.txt')).text()).trim().split('\n').map((l) => {
    const t = l.indexOf('\t'); return { size: +l.slice(0, t), path: l.slice(t + 1) };
  });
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
      FS.mkdir('/game');
      list.forEach((f) => { if (isLazy(f.path)) addRemote(f.path, f.size); });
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
}

onmessage = (e) => {
  if (e.data.type === 'start') start(e.data).catch((err) => postMessage({ type: 'error', text: String(err && err.stack || err) }));
  else if (e.data.type === 'sync') syncSaves().then(() => postMessage({ type: 'synced' }));
};
