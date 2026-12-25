#include "../decomp.h"

/* forwards to Text_ApplyStyle with `this` shifted by -0x3c4 and three arguments */
GAME_FN(0x47bd50, THISCALL, uint32_t, JapaneseText_SetUpFont, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(Text_ApplyStyle, self - 0x3c4, a, b, c);
}
