#include "../decomp.h"

/* updates visibility flags of self from the object at self+0xa0 and its target position */
GAME_FN(0x447bf0, THISCALL, void, sub_447bf0_447bf0, (uint8_t *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t obj, vt, edi, ebp, bl;

    if (FIELD(uint8_t, self, 0xc3) == 0)
        return;

    obj = FIELD(uint32_t, self, 0xa0);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 4), obj, (uint32_t)(frame + 0xc), (uint32_t)(frame + 8));

    edi = FIELD(uint32_t, frame, 8);
    ebp = FIELD(uint32_t, frame, 0xc);

    if ((CALL_THIS(0x447d80, self, ebp, edi) & 0xff) != 0) {
        uint32_t ebx = CALL_THIS(0x417f40, (uint32_t)(self + 0x10), 0);
        vt = FIELD(uint32_t, ebx, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x40), ebx);
        edi = edi - FIELD(uint32_t, self, 0xb4);
        ebp = ebp - FIELD(uint32_t, self, 0xac);
        vt = FIELD(uint32_t, ebx, 0);
        bl = (CALL_THIS(FIELD(uint32_t, vt, 0x6c), ebx, ebp, edi) != 0);
    } else {
        bl = 0;
    }

    obj = FIELD(uint32_t, self, 0xa0);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x14), obj, (uint32_t)(frame + 4), (uint32_t)(frame + 5));

    obj = FIELD(uint32_t, self, 0xa0);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x30), obj, (uint32_t)(frame + 6), (uint32_t)(frame + 7));

    FIELD(uint8_t, self, 0xbe) = 0;

    {
        uint32_t c0 = FIELD(uint8_t, self, 0xc0);
        uint32_t c1 = FIELD(uint8_t, self, 0xc1);
        uint32_t cl = ((frame[4] & c0) != 0 || (frame[5] & c1) != 0);
        uint32_t al = ((frame[6] & c0) != 0 || (frame[7] & c1) != 0);
        FIELD(uint8_t, self, 0xbf) = (uint8_t)al;

        if (cl != 0 && bl != 0) {
            FIELD(uint8_t, self, 0xbd) = 1;
            obj = FIELD(uint32_t, self, 0xa0);
            vt = FIELD(uint32_t, obj, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x18), obj);
        }
        if (bl != 0) {
            if (FIELD(uint8_t, self, 0xbf) == 0 || FIELD(uint8_t, self, 0xbd) == 0) {
                if ((CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 6) & 0xff) == 0)
                    goto done;
            }
            FIELD(uint8_t, self, 0xbe) = 1;
        }
        FIELD(uint8_t, self, 0xbd) = 0;
    }
done:
    FIELD(uint8_t, self, 0xc4) = (FIELD(uint8_t, self, 0xbe) != 0) ? 1 : 0;
}
