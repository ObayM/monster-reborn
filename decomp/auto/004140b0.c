#include "../decomp.h"

/* sets up four stored fields and picks state 6 or 7 depending on flags */
GAME_FN(0x4140b0, THISCALL, void, AttackDisplay_SetResult, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    FIELD(uint32_t, self, 0x28) = a;
    FIELD(uint32_t, self, 0x30) = c;
    uint32_t e = FIELD(uint32_t, self, 0x24);
    FIELD(uint32_t, self, 0x2c) = b;
    FIELD(uint32_t, self, 0x34) = d;
    FIELD(uint32_t, self, 0x14) = 0;
    if (e != 0xffffffffu) {
        uint32_t i = (FIELD(uint32_t, self, 0x18) == 0) ? 1 : 0;
        if ((FIELD(uint8_t, self, 0x30 + i * 4) & 2) == 0 && FIELD(uint32_t, self, 0x28 + i * 4) == 0) {
            FIELD(uint32_t, self, 0x10) = 6;
            return;
        }
    }
    FIELD(uint32_t, self, 0x10) = 7;
}
