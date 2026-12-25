#include "../decomp.h"

/* forwards to ApplyTextAndStyle_564690 with `this` shifted by -0x3c4 and three arguments */
GAME_FN(0x47bd50, THISCALL, uint32_t, sub_47bd50, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(ApplyTextAndStyle_564690, self - 0x3c4, a, b, c);
}
