#include "../decomp.h"

/* Hit-test: converts the point from a virtual call into local coords and sets this+0x24 to a region code (-2..3) */
GAME_FN(0x4867f0, THISCALL, void, sub_4867f0_4867f0, (uint32_t *self)) {
    uint32_t ref[4]; /* shared-ref: vtbl, obj, next, prev */
    int32_t x, y;
    uint32_t r, o;
    int32_t a, b, c, base, lo, hi;

    r = CALL_THIS(((uint32_t *)self[0])[9], self, ref);
    o = FIELD(uint32_t, r, 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 4), o, &x, &y);

    ref[0] = 0x5daa58;
    if (ref[2] != 0) {
        if (ref[2] == (uint32_t)ref) {
            if (ref[1] != 0) {
                uint32_t ob = ref[1];
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ob, 0), 0x24), ob, 1);
            }
        } else {
            FIELD(uint32_t, ref[2], 0xc) = ref[3];
            FIELD(uint32_t, ref[3], 8) = ref[2];
        }
    }

    a = x - (int32_t)(self[6] + self[5]);
    b = y - (int32_t)(self[8] + self[7]);
    if ((uint8_t)self[0x14] != 0) {
        int32_t t = a;
        a = b;
        b = t;
    }
    self[9] = 0;
    if (a < 0) return;
    if (a >= (int32_t)self[0x10]) return;
    if (b < 0) return;
    base = (int32_t)self[0x11];
    hi = (int32_t)self[0x13];
    if (b >= hi + base * 2) return;
    if (self[0xb] == 3) {
        c = (int32_t)self[0x30 / 4];
    } else {
        int32_t d = (int32_t)self[0x17] - (int32_t)self[0x16];
        int32_t p = ((int32_t)self[0x13] - (int32_t)self[0x12]) * ((int32_t)self[0x15] - (int32_t)self[0x16]);
        c = (d / 2 + p) / d;
    }
    if (b < base) { self[9] = (uint32_t)-1; return; }
    if (b >= (int32_t)self[0x13] + base) { self[9] = 1; return; }
    if (b < base + c) { self[9] = (uint32_t)-2; return; }
    lo = (int32_t)self[0x12] + base + c;
    if (b >= lo) { self[9] = 2; return; }
    self[9] = 3;
    self[0xc] = (uint32_t)c;
}
