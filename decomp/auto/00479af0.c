#include "../decomp.h"

/* per-frame counter at +0x9f8: increments, resets to 0 once any of the 0x58 entries reports nonzero */
GAME_FN(0x479af0, THISCALL, void, GameKeys_Update, (uint32_t self)) {
    int32_t i;
    CALL(KeyBindings_Update, self);
    FIELD(uint32_t, self, 0x9f8) = FIELD(uint32_t, self, 0x9f8) + 1;
    for (i = 0; i < 0x58; i++) {
        if ((uint8_t)CALL(Keys_IsHeld, self, i) != 0) {
            FIELD(uint32_t, self, 0x9f8) = 0;
            return;
        }
    }
}
