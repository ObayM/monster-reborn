#include "../decomp.h"

/* advances a counter by 8 modulo 256 and resets it if the global epoch changed */
GAME_FN(0x40e010, THISCALL, void, AffectMarks_Update, (uint8_t *self)) {
    uint32_t v = (FIELD(uint32_t, self, 0x10) + 8) & 0xff;
    uint32_t g;
    FIELD(uint32_t, self, 0x10) = v;
    g = Cursor_CardObject;
    if (g != 0 && FIELD(uint32_t, self, 0x124) != g) {
        FIELD(uint32_t, self, 0x10) = 0;
    }
    FIELD(uint32_t, self, 0x124) = g;
}
