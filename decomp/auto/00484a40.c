#include "../decomp.h"

/* Releases the object's shared-reference, string, and container members before the final subobject cleanup. */
GAME_FN(0x484a40, THISCALL, uint32_t, sub_484a40, (uint8_t *self)) {
    uint32_t next;
    uint32_t obj32;
    uint32_t x, y, z;
    uint32_t vtbl, fn;
    uint8_t *sub;
    uint8_t *s;
    uint8_t *hdr;
    uint8_t c;
    uint32_t val78, val7c, res, old_end;
    uint8_t *vec;
    uint8_t *cur;
    uint8_t *limit;
    uint32_t p;

    FIELD(uint32_t, self, 0xa8) = 0x5da9f0;
    next = FIELD(uint32_t, self, 0xb0);
    if (next != 0) {
        if ((uint8_t *)next == self + 0xa8) {
            obj32 = FIELD(uint32_t, self, 0xac);
            if (obj32 != 0) {
                vtbl = *(uint32_t *)obj32;
                fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, (void *)obj32, 1);
            }
        } else {
            x = FIELD(uint32_t, self, 0xb4);
            FIELD(uint32_t, (uint8_t *)next, 0xc) = x;
            y = FIELD(uint32_t, self, 0xb4);
            z = FIELD(uint32_t, self, 0xb0);
            FIELD(uint32_t, (uint8_t *)y, 0x8) = z;
        }
        FIELD(uint32_t, self, 0xb4) = 0;
        FIELD(uint32_t, self, 0xb0) = 0;
    }
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xa8) = 0x5da448;
    FIELD(uint32_t, self, 0xa4) = 0x5da8dc;

    sub = self + 0x18;
    s = (uint8_t *)FIELD(uint32_t, sub, 0x80);
    if (s != 0) {
        hdr = s - 1;
        c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0x0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    val78 = FIELD(uint32_t, sub, 0x60);
    val7c = FIELD(uint32_t, sub, 0x64);
    vec = sub + 0x5c;
    res = CALL(Range_MoveFlagPtr, val7c, val7c, val78);
    old_end = FIELD(uint32_t, vec, 0x8);
    CALL_THIS(AT_Range_DestroyObjects, vec, res, old_end);
    FIELD(uint32_t, vec, 0x8) = res;

    limit = (uint8_t *)res;
    cur = (uint8_t *)FIELD(uint32_t, vec, 0x4);
    while (cur != limit) {
        CALL(Obj_ScalarDelete_40f0a0, cur, 0);
        cur += 8;
    }
    p = FIELD(uint32_t, vec, 0x4);
    CALL(sub_54a2d0, p);
    FIELD(uint32_t, vec, 0x4) = 0;
    FIELD(uint32_t, vec, 0x8) = 0;
    FIELD(uint32_t, vec, 0xc) = 0;
    CALL(sub_549630, sub);
    return CALL(sub_45cfe0, self);
}
