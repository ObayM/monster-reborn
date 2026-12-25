#include "../decomp.h"

GAME_FN(0x45af80, THISCALL, uint32_t, Holder_SetColorAt, (uint8_t *holder, int32_t x, int32_t y)) {
    return CALL(Canvas_SetKeyFromPixel, FIELD(void *, holder, 8), x, y);
}
