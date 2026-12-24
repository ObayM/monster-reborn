#include "../decomp.h"

/* computes a position in ms from a cursor and ring-buffer-like state; falls back to field -0x54 */
GAME_FN(0x490d60, THISCALL, int32_t, sub_490d60_490d60, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t slot_hi, ret1c, ebx, edi, r;
    uint32_t *obj18 = FIELD(uint32_t *, self, -0x18);

    if (obj18 != NULL) {
        CALL_STD(((uint32_t *)*obj18)[4], obj18, frame + 0x10, frame + 0xc);

        {
            uint32_t *obj1c = FIELD(uint32_t *, self, -0x1c);
            ret1c = CALL_THIS(((uint32_t *)*obj1c)[4], obj1c);
        }

        slot_hi = FIELD(uint32_t, frame, 0x10);
        edi = FIELD(uint32_t, self, -0x10);
        FIELD(uint32_t, frame, 0xc) = ret1c;

        if (ret1c < slot_hi) {
            uint32_t *obj1c = FIELD(uint32_t *, self, -0x1c);
            ebx = CALL_THIS(((uint32_t *)*obj1c)[6], obj1c) + (ret1c - slot_hi);
        } else if (ret1c > slot_hi) {
            ebx = ret1c - slot_hi;
        } else {
            if (FIELD(uint8_t, self, -0x55) == 0)
                return FIELD(int32_t, self, -0x54);
            {
                uint32_t *obj1c = FIELD(uint32_t *, self, -0x1c);
                ebx = CALL_THIS(((uint32_t *)*obj1c)[6], obj1c);
            }
        }

        {
            uint32_t *obj3c = FIELD(uint32_t *, self, -0x3c);
            r = CALL_THIS(((uint32_t *)*obj3c)[0xb], obj3c, FIELD(uint32_t, self, -0x54));
        }

        edi = edi - ebx;
        r = (uint32_t)(r + edi) % FIELD(uint32_t, self, -8);

        {
            uint8_t *p = FIELD(uint8_t *, self, -0x5c);
            uint8_t *c = (uint8_t *)(FIELD(uint32_t, p, 4) + (uint32_t)self - 0x5c);
            uint32_t *vt = *(uint32_t **)c;
            uint8_t *o = (uint8_t *)CALL_THIS(vt[0xa], c);

            if (o != NULL && FIELD(uint32_t, o, 8) != 0) {
                uint32_t res = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), r, 1000, FIELD(uint32_t, o, 8));
                return (int32_t)res;
            }
        }
    }

    return FIELD(int32_t, self, -0x54);
}
