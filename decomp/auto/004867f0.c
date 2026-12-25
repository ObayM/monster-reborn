#include "../decomp.h"

/* Hit-test: maps the cursor point into local coordinates and stores a region code at this+0x24 */
typedef struct HitLocal {
    uint32_t x;        /* 0x00 */
    uint32_t y;        /* 0x04 */
    uint32_t ref[4];   /* 0x08 */
} HitLocal;
_Static_assert(offsetof(HitLocal, x) == 0x00 &&
               offsetof(HitLocal, y) == 0x04 &&
               offsetof(HitLocal, ref) == 0x08, "HitLocal");

GAME_FN(0x4867f0, THISCALL, void, ScrollBar_SetHitRegion, (uint32_t *self)) {
    HitLocal loc = {0};
    uint32_t r, o, a, b, base, hi, c, num;
    int32_t sd, half;

    r = CALL_THIS(((uint32_t *)self[0])[9], self, loc.ref);
    o = FIELD(uint32_t, r, 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 4), o, &loc.x, &loc.y);

    loc.ref[0] = ADDR(SharedRef_MouseVtable);
    if (loc.ref[2] != 0) {
        if (loc.ref[2] == (uint32_t)(uintptr_t)&loc.ref[0]) {
            if (loc.ref[1] != 0) {
                uint32_t ob = loc.ref[1];
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ob, 0), 0x24), ob, 1);
            }
        } else {
            FIELD(uint32_t, loc.ref[2], 0xc) = loc.ref[3];
            FIELD(uint32_t, loc.ref[3], 0x8) = loc.ref[2];
        }
    }

    a = loc.x - (self[6] + self[5]);
    b = loc.y - (self[8] + self[7]);
    if ((uint8_t)self[0x14] != 0) {
        uint32_t t = a;
        a = b;
        b = t;
    }

    self[9] = 0;
    if ((int32_t)a < 0) return;
    if ((int32_t)a >= (int32_t)self[0x10]) return;
    if ((int32_t)b < 0) return;

    base = self[0x11];
    hi = self[0x13];
    if ((int32_t)b >= (int32_t)(hi + base * 2u)) return;

    if (self[0xb] == 3) {
        c = self[0xc];
    } else {
        uint32_t d = self[0x17] - self[0x16];
        sd = (int32_t)d;
        half = sd / 2;
        num = (self[0x13] - self[0x12]) * (self[0x15] - self[0x16]) + (uint32_t)half;
        c = (uint32_t)((int32_t)num / sd);
    }

    if ((int32_t)b < (int32_t)base) {
        self[9] = 0xffffffffu;
        return;
    }
    if ((int32_t)b >= (int32_t)(self[0x13] + base)) {
        self[9] = 1;
        return;
    }
    if ((int32_t)b < (int32_t)(base + c)) {
        self[9] = 0xfffffffeu;
        return;
    }
    if ((int32_t)b >= (int32_t)(self[0x12] + base + c)) {
        self[9] = 2;
        return;
    }
    self[9] = 3;
    self[0xc] = c;
}
