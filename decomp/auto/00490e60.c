#include "../decomp.h"

/* tears down/clears sub-object members (virtual calls and deletes), then zeroes two flag bytes; returns 0 */
GAME_FN(0x490e60, THISCALL, uint32_t, sub_490e60_490e60, (uint8_t *self)) {
    uint32_t base = FIELD(uint32_t, self, -0x5c);
    uint32_t off = FIELD(uint32_t, base, 4);
    uint8_t *sub = (uint8_t *)(off + (uint32_t)self - 0x5c);
    uint32_t *vt = (uint32_t *)FIELD(uint32_t, sub, 0);
    CALL_THIS(vt[2], sub, 0);

    uint32_t *p = (uint32_t *)FIELD(uint32_t, self, -0x18);
    if (p != 0) {
        uint32_t pv = p[0];
        CALL_THIS(((uint32_t *)pv)[2], pv, (uint32_t)p);
        FIELD(uint32_t, self, -0x18) = 0;
    }
    uint32_t *q = (uint32_t *)FIELD(uint32_t, self, -0x3c);
    if (q != 0) {
        CALL_THIS(((uint32_t *)q[0])[1], q);
        FIELD(uint32_t, self, -0x3c) = 0;
    }
    uint32_t *r = (uint32_t *)FIELD(uint32_t, self, -0x1c);
    if (r != 0) {
        CALL_THIS(((uint32_t *)r[0])[0], r, 1);
        FIELD(uint32_t, self, -0x1c) = 0;
    }
    FIELD(uint8_t, self, -0x55) = 0;
    FIELD(uint8_t, self, -0x56) = 0;
    return 0;
}
