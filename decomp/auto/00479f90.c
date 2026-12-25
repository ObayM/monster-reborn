#include "../decomp.h"

/* per-frame counter at +0x9fc: reset to 0 if any of 0x34 inputs is active, else increments saturating at 0xff */
GAME_FN(0x479f90, THISCALL, uint32_t, TextKeys_Update, (uint8_t *self)) {
    uint32_t r;
    int32_t i;
    uint32_t v;
    CALL(KeyBindings_Update, self);
    i = 0;
    do {
        r = CALL(Keys_IsPressed, self, i);
        if ((uint8_t)r != 0) {
            FIELD(uint32_t, self, 0x9fc) = 0;
            return r;
        }
        i++;
    } while (i < 0x34);
    v = FIELD(uint32_t, self, 0x9fc) + 1;
    if (v >= 0xff) {
        v = 0xff;
    }
    FIELD(uint32_t, self, 0x9fc) = v;
    return v;
}
