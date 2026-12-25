#include "../decomp.h"

/* destructor: tears down shared-ref at +0x9c, refcounted string at +0x90, vector at +0x70, then base dtors */
GAME_FN(0x448080, THISCALL, uint32_t, sub_448080, (uint8_t *self)) {
    uint8_t *base = self + 0x10;
    uint8_t *sr = self + 0x9c;
    uint8_t *vec = base + 0x5c;
    uint32_t ebx, ebp;
    uint32_t p;

    FIELD(uint32_t, sr, 0) = 0x5db008;
    p = FIELD(uint32_t, sr, 8);
    if (p != 0) {
        if (p == (uint32_t)sr) {
            uint32_t obj = FIELD(uint32_t, sr, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x24), obj, 1);
            }
        } else {
            FIELD(uint32_t, p, 0xc) = FIELD(uint32_t, sr, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, sr, 0xc), 8) = FIELD(uint32_t, sr, 8);
        }
        FIELD(uint32_t, sr, 0xc) = 0;
        FIELD(uint32_t, sr, 8) = 0;
    }
    FIELD(uint32_t, sr, 4) = 0;
    FIELD(uint32_t, sr, 0) = 0x5da448;

    p = FIELD(uint32_t, base, 0x80);
    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x80) = 0;
    FIELD(uint32_t, base, 0x84) = 0;
    FIELD(uint32_t, base, 0x88) = 0;
    FIELD(uint32_t, base, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);

    ebp = FIELD(uint32_t, base, 0x64);
    ebx = FIELD(uint32_t, base, 0x60);
    (void)ebp;
    CALL_THIS(AT_Range_DestroyObjects, vec, ebx, FIELD(uint32_t, vec, 8));
    FIELD(uint32_t, vec, 8) = ebx;
    ebp = FIELD(uint32_t, vec, 4);
    while (ebp != ebx) {
        CALL(Obj_ScalarDelete_40f0a0, ebp, 0);
        ebp += 8;
    }
    CALL(sub_54a2d0, FIELD(uint32_t, vec, 4));
    FIELD(uint32_t, vec, 4) = 0;
    FIELD(uint32_t, vec, 8) = 0;
    FIELD(uint32_t, vec, 0xc) = 0;
    CALL(sub_549630, base);
    return CALL(sub_45cfe0, self);
}
