#include "../decomp.h"

/* rebuilds an object from its saved fields; returns 1 if the virtual resize (+0x68) succeeded, else 0 */
GAME_FN(0x564900, THISCALL, uint32_t, sub_564900, (uint32_t self)) {
    uint32_t buf[0x20];
    uint32_t w, h;
    uint32_t vt;

    vt = FIELD(uint32_t, self, 0);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, vt, 0x3c), self) == 0) {
        CALL(Font_Measure, self + 0x80, (uint32_t)&FIELD(uint32_t, buf, 4), (uint32_t)&FIELD(uint32_t, buf, 8));
        w = FIELD(uint32_t, buf, 4);
        if (w == 0 || (h = FIELD(uint32_t, buf, 8)) == 0) {
            h = 1;
            w = 1;
            FIELD(uint32_t, buf, 8) = h;
            FIELD(uint32_t, buf, 4) = w;
        }
        if (FIELD(uint8_t, self, 0xd4) != 0) {
            uint32_t t = w;
            w = h;
            h = t;
            FIELD(uint32_t, buf, 4) = w;
            FIELD(uint32_t, buf, 8) = h;
        }
        vt = FIELD(uint32_t, self, 0);
        if (CALL_THIS(FIELD(uint32_t, vt, 0x68), self, w, h, 0) != 0) {
            return 1;
        }
    }
    CALL(sub_560e50, (uint32_t)&FIELD(uint32_t, buf, 0x10));
    CALL(String_AssignSub, (uint32_t)&FIELD(uint32_t, buf, 0x20), self + 0x84, 0, GAME_VAR(uint32_t, 0x5da354));
    FIELD(uint32_t, buf, 0x30) = FIELD(uint32_t, self, 0x94);
    FIELD(uint32_t, buf, 0x38) = FIELD(uint32_t, self, 0x9c);
    FIELD(uint32_t, buf, 0x3c) = FIELD(uint32_t, self, 0xa0);
    FIELD(uint32_t, buf, 0x34) = FIELD(uint32_t, self, 0x98);
    FIELD(uint32_t, buf, 0x40) = FIELD(uint32_t, self, 0xa4);
    CALL(String_AssignSub, (uint32_t)&FIELD(uint32_t, buf, 0x44), self + 0xa8, 0, GAME_VAR(uint32_t, 0x5da354));
    FIELD(uint32_t, buf, 0x58) = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, buf, 0x54) = FIELD(uint32_t, self, 0xb8);
    FIELD(uint8_t, buf, 0x5e) = FIELD(uint8_t, self, 0xc2);
    FIELD(uint8_t, buf, 0x5c) = FIELD(uint8_t, self, 0xc0);
    FIELD(uint32_t, buf, 0x60) = FIELD(uint32_t, self, 0xc4);
    FIELD(uint8_t, buf, 0x5d) = FIELD(uint8_t, self, 0xc1);
    FIELD(uint32_t, buf, 0x68) = FIELD(uint32_t, self, 0xcc);
    FIELD(uint8_t, buf, 0xc) = FIELD(uint8_t, self, 0xd4);
    FIELD(uint32_t, buf, 0x64) = FIELD(uint32_t, self, 0xc8);
    FIELD(uint32_t, buf, 0x6c) = FIELD(uint32_t, self, 0xd0);
    CALL(sub_560ec0, (uint32_t)&FIELD(uint32_t, buf, 0x10), FIELD(uint8_t, buf, 0xc));
    CALL(sub_560ed0, (uint32_t)&FIELD(uint32_t, buf, 0x10));
    CALL(Blit_DispatchByMode, self, (uint32_t)&FIELD(uint32_t, buf, 0x10), 0, 0, 0, 0, 0);
    FIELD(uint32_t, self, 0xd8) = 1;
    FIELD(uint32_t, buf, 0x10) = 0x5db48c;
    CALL(StrPair_Destroy, (uint32_t)&FIELD(uint32_t, buf, 0x1c));
    CALL(sub_4969f0, (uint32_t)&FIELD(uint32_t, buf, 0x10));
    return 0;
}
