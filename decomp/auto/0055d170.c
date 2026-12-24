#include "../decomp.h"

GAME_FN(0x55d170, THISCALL, void, sub_55d170, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0x20);
    FIELD(uint32_t, self, 0x20) = p - 4;
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, (void *)p, 0));
    if (FIELD(uint32_t, self, 0x2c) == 0) {
        if (FIELD(uint32_t, self, 0x10) == FIELD(uint32_t, self, 0x20)) {
            uint32_t q = FIELD(uint32_t, self, 0x10);
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, (void *)q, 0));
        }
        FIELD(uint32_t, self, 0x04) = 0;
        FIELD(uint32_t, self, 0x08) = 0;
        FIELD(uint32_t, self, 0x0c) = 0;
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0x14) = 0;
        FIELD(uint32_t, self, 0x18) = 0;
        FIELD(uint32_t, self, 0x1c) = 0;
        FIELD(uint32_t, self, 0x20) = 0;
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x24));
        return;
    }
    uint32_t a = FIELD(uint32_t, self, 0x20);
    uint32_t d = FIELD(uint32_t, (void *)a, 0);
    FIELD(uint32_t, self, 0x14) = d;
    FIELD(uint32_t, self, 0x18) = d + 0xff0;
    FIELD(uint32_t, self, 0x1c) = d + 0xff0;
    FIELD(uint32_t, self, 0x20) = a;
}
