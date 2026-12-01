// Saved game files, keyed by their path inside the game folder.
const open = () => new Promise((res, rej) => {
  const r = indexedDB.open('monster-reborn', 1);
  r.onupgradeneeded = () => r.result.createObjectStore('files');
  r.onsuccess = () => res(r.result);
  r.onerror = () => rej(r.error);
});
const tx = async (mode, fn) => {
  const db = await open();
  return new Promise((res, rej) => {
    const t = db.transaction('files', mode), out = fn(t.objectStore('files'));
    t.oncomplete = () => { db.close(); res(out && out.result); };
    t.onerror = () => { db.close(); rej(t.error); };
  });
};
export const dbPut = (path, data) => tx('readwrite', (s) => { s.put(data, path); });
export const dbDelete = (path) => tx('readwrite', (s) => { s.delete(path); });
export const dbClear = () => tx('readwrite', (s) => { s.clear(); });
export async function dbGetAll() {
  const db = await open();
  return new Promise((res, rej) => {
    const out = [], t = db.transaction('files', 'readonly');
    t.objectStore('files').openCursor().onsuccess = (e) => {
      const c = e.target.result;
      if (c) { out.push([c.key, c.value]); c.continue(); }
    };
    t.oncomplete = () => { db.close(); res(out); };
    t.onerror = () => { db.close(); rej(t.error); };
  });
}
export async function dbReplaceAll(entries) {
  await dbClear();
  for (const [p, d] of entries) await dbPut(p, d);
}
