#include "../decomp.h"

/* computes a position (in ms) from a play cursor and ring-buffer-like state; falls back to field -0x54 */
GAME_FN(0x490d60, THISCALL, int32_t, sub_490d60_490d60, (uint8_t *self)) {
    uint32_t a, b, ebx, edi, r;
    uint32_t *obj18 = FIELD(uint32_t *, self, -0x18);
    uint32_t *obj1c;
    uint32_t *obj3c;
    uint32_t res;
    if (obj18 != NULL) {
        CALL_STD(((uint32_t *)*obj18)[4], obj18, &b, &a);
        obj1c = FIELD(uint32_t *, self, -0x1c);
        a = CALL_THIS(((uint32_t *)*obj1c)[4], obj1c);
        edi = FIELD(uint32_t, self, -0x10);
        if (a < b) {
            obj1c = FIELD(uint32_t *, self, -0x1c);
            ebx = CALL_THIS(((uint32_t *)*obj1c)[6], obj1c) + (a - b);
        } else if (a > b) {
            ebx = a - b;
        } else {
            if (FIELD(uint8_t, self, -0x55) == 0)
                return FIELD(int32_t, self, -0x54);
            obj1c = FIELD(uint32_t *, self, -0x1c);
            ebx = CALL_THIS(((uint32_t *)*obj1c)[6], obj1c);
        }
        obj3c = FIELD(uint32_t *, self, -0x3c);
        r = CALL_THIS(((uint32_t *)*obj3c)[0xb], obj3c, FIELD(uint32_t, self, -0x54));
        edi = edi - ebx;
        r = (r + edi) % FIELD(uint32_t, self, -8);
        {
            uint8_t *p = FIELD(uint8_t *, self, -0x5c);
            uint8_t *c = (uint8_t *)(FIELD(uint32_t, p, 4) + (uint32_t)self - 0x5c);
            uint32_t *vt = *(uint32_t **)c;
            uint8_t *o = (uint8_t *)CALL_THIS(vt[0xa], c);
            if (o != NULL && FIELD(uint32_t, o, 8) != 0) {
                res = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), r, 1000, FIELD(uint32_t, o, 8));
                return (int32_t)res;
            }
        }
    }
    return FIELD(int32_t, self, -0x54);
}
