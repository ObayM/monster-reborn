#include "../decomp.h"

/* releases up to three owned resources (ptr at +0x10/+0x1c/+0x28, owned flag at +0x14/+0x20/+0x2c) and clears the pointers */
GAME_FN(0x549780, THISCALL, void, sub_549780_549780, (uint32_t self)) {
    if (FIELD(uint32_t, self, 0x10) != 0 && FIELD(uint8_t, self, 0x14) != 0) {
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x10));
        FIELD(uint8_t, self, 0x14) = 0;
    }
    FIELD(uint32_t, self, 0x10) = 0;
    if (FIELD(uint32_t, self, 0x1c) != 0 && FIELD(uint8_t, self, 0x20) != 0) {
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x1c));
        FIELD(uint8_t, self, 0x20) = 0;
    }
    FIELD(uint32_t, self, 0x1c) = 0;
    if (FIELD(uint32_t, self, 0x28) != 0 && FIELD(uint8_t, self, 0x2c) != 0) {
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x28));
        FIELD(uint8_t, self, 0x2c) = 0;
    }
    FIELD(uint32_t, self, 0x28) = 0;
}
