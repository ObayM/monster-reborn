#include "../decomp.h"

/* releases/links a ref-counted string-like object after calling 0x482df0 on a stack-built object */
GAME_FN(0x482b60, THISCALL, void, sub_482b60, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    volatile uint32_t *o = &a;
    CALL_THIS(0x482df0, self, FIELD(uint32_t, self, 8), 1, (uint32_t)o);
    o[0] = 0x5dbb3c;
    uint32_t p4 = o[2];
    if (p4 != 0) {
        if (p4 == (uint32_t)o) {
            uint32_t s = o[1];
            if (s != 0) {
                uint32_t str = FIELD(uint32_t, s, 8);
                if (str != 0) {
                    uint32_t cnt = str - 1;
                    uint8_t al = FIELD(uint8_t, cnt, 0);
                    if (al == 0 || al == 0xff) {
                        CALL_CDECL(0x54a2d0, cnt);
                    } else {
                        FIELD(uint8_t, cnt, 0) = (uint8_t)(al - 1);
                    }
                }
                FIELD(uint32_t, s, 8) = 0;
                FIELD(uint32_t, s, 0xc) = 0;
                FIELD(uint32_t, s, 0x10) = 0;
                CALL_CDECL(0x54a2d0, s);
                return;
            }
        } else {
            FIELD(uint32_t, p4, 0xc) = o[3];
            FIELD(uint32_t, o[3], 8) = o[2];
        }
    }
}
