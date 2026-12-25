#include "../decomp.h"

/* releases GDI DC/bitmap and owned buffers, then clears the state fields */
GAME_FN(0x497550, THISCALL, void, Canvas_Release, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0x60) != 0) {
        WIN32(DeleteDC, FIELD(uint32_t, self, 0x60));
        FIELD(uint32_t, self, 0x60) = 0;
    }
    if (FIELD(uint32_t, self, 0x5c) != 0) {
        WIN32(DeleteObject, FIELD(uint32_t, self, 0x5c));
        FIELD(uint32_t, self, 0x5c) = 0;
        FIELD(uint32_t, self, 0x4) = 0;
    } else if (FIELD(uint32_t, self, 0x4) != 0) {
        CALL(Mem_Free, FIELD(uint32_t, self, 0x4));
        FIELD(uint32_t, self, 0x4) = 0;
    }
    FIELD(uint32_t, self, 0x8) = 0;
    if (FIELD(uint32_t, self, 0x20) != 0 && FIELD(uint8_t, self, 0x24) != 0) {
        CALL(Mem_Free, FIELD(uint32_t, self, 0x20));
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
