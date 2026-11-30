#include "../decomp.h"

/* per-frame counter at +0x9f8: increments, resets to 0 once any of the 0x58 entries reports nonzero */
GAME_FN(0x479af0, THISCALL, void, sub_479af0, (uint32_t self)) {
    int32_t i;
    CALL_THIS(0x566360, self);
    FIELD(uint32_t, self, 0x9f8) = FIELD(uint32_t, self, 0x9f8) + 1;
    for (i = 0; i < 0x58; i++) {
        if ((uint8_t)CALL_THIS(0x566450, self, i) != 0) {
            FIELD(uint32_t, self, 0x9f8) = 0;
            return;
        }
    }
}
