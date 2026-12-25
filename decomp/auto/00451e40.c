#include "../decomp.h"

/* advances the progress at [this+0x10] by 4 until it reaches 0x200, then clears the byte flag at [this+0x14] */
GAME_FN(0x451e40, THISCALL, uint32_t, DuelEndEffect_Update, (uint8_t *self)) {
    uint32_t progress = FIELD(uint32_t, self, 0x10);
    if (progress == 0x200) {
        FIELD(uint8_t, self, 0x14) = 0;
        return 0x200;
    }
    progress += 4;
    FIELD(uint32_t, self, 0x10) = progress;
    return progress;
}
