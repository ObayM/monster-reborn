#include "../decomp.h"

/* forwards to Text_ApplyStyle with `this` shifted by -0x3c4 and three arguments */
GAME_FN(0x47bd50, THISCALL, uint32_t, JapaneseText_SetUpFont, (uint8_t *self, uint32_t target, uint32_t source, uint32_t text)) {
    return CALL(Text_ApplyStyle, self - 0x3c4, target, source, text);
}
