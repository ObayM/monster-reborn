// Pulls 44.1 kHz s16 stereo out of the core's ring buffer in shared memory.
class YgoAudio extends AudioWorkletProcessor {
  constructor(opts) {
    super();
    const { buffer, addr } = opts.processorOptions;
    this.idx = new Uint32Array(buffer, addr + 16408, 2);    // au_write, au_read
    this.ring = new Int16Array(buffer, addr + 16416, 16384 * 2);
  }
  process(inputs, outputs) {
    const [l, r] = outputs[0], n = l.length;
    const w = Atomics.load(this.idx, 0);
    let rd = Atomics.load(this.idx, 1), avail = (w - rd) >>> 0;
    if (avail > 4096) { rd = (w - 2048) >>> 0; avail = 2048; }   // keep latency near the native frontend's
    for (let i = 0; i < n; i++) {
      if (avail) {
        const p = (rd % 16384) * 2;
        l[i] = this.ring[p] / 32768; if (r) r[i] = this.ring[p + 1] / 32768;
        rd = (rd + 1) >>> 0; avail--;
      } else { l[i] = 0; if (r) r[i] = 0; }
    }
    Atomics.store(this.idx, 1, rd);
    return true;
  }
}
registerProcessor('ygo-audio', YgoAudio);
