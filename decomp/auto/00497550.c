#include "../decomp.h"

/* releases GDI DC/bitmap and owned buffers, then clears the state fields */
GAME_FN(0x497550, THISCALL, void, sub_497550, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0x60) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da038), FIELD(uint32_t, self, 0x60));
        FIELD(uint32_t, self, 0x60) = 0;
    }
    if (FIELD(uint32_t, self, 0x5c) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da03c), FIELD(uint32_t, self, 0x5c));
        FIELD(uint32_t, self, 0x5c) = 0;
        FIELD(uint32_t, self, 0x4) = 0;
    } else if (FIELD(uint32_t, self, 0x4) != 0) {
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x4));
        FIELD(uint32_t, self, 0x4) = 0;
    }
    FIELD(uint32_t, self, 0x8) = 0;
    if (FIELD(uint32_t, self, 0x20) != 0 && FIELD(uint8_t, self, 0x24) != 0) {
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x20));
        FIELD(uint8_t, self, 0x24) = 0;
    }
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint8_t, self, 0x64) = 0;
    FIELD(uint8_t, self, 0xad) = 0;
    FIELD(uint8_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
}
