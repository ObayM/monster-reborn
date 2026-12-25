#include "../decomp.h"

/* advances a counter by 8 and records whether the result is signed-less than 0x100 */
GAME_FN(0x4538d0, THISCALL, void, CardFadeEffect_Update, (uint8_t *self)) {
    int32_t v = (int32_t)(FIELD(uint32_t, self, 0x10) + 8);
    FIELD(int32_t, self, 0x10) = v;
    FIELD(uint8_t, self, 0x4) = (uint8_t)(v < 0x100);
}
