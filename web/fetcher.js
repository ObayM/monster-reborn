// Fetches byte ranges of game files (or, with whole set, a whole piece file) for game-worker.js into
// shared buffers: word 0 becomes 1 when the data is in (2 on failure), word 1 holds the length, the
// bytes start at offset 8.
onmessage = async (e) => {
  const { url, start, end, whole, sab } = e.data, st = new Int32Array(sab, 0, 2);
  try {
    const res = await fetch(url, whole ? {} : { headers: { Range: `bytes=${start}-${end - 1}` } });
    if (res.status !== 206 && res.status !== 200) throw new Error(`HTTP ${res.status}`);
    let data = new Uint8Array(await res.arrayBuffer());
    if (!whole && res.status === 200) data = data.subarray(start, end);
    if (data.length !== end - start) throw new Error(`got ${data.length} bytes`);
    new Uint8Array(sab, 8).set(data);
    st[1] = data.length;
    Atomics.store(st, 0, 1);
  } catch (err) {
    console.log(`fetch failed: ${url} ${start}-${end}: ${err}`);
    Atomics.store(st, 0, 2);
  }
  Atomics.notify(st, 0);
};
