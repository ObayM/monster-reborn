#include "../decomp.h"

/* centres a position using the extents from NumberFont_MeasureWidth and NumberFont_GetHeight, then forwards to NumberFont_Draw */
GAME_FN(0x480690, THISCALL, uint32_t, NumberFont_DrawCentered, (void *self, uint32_t a1, int32_t x, int32_t y, uint32_t a4, uint32_t a5, uint32_t a6)) {
    int32_t w = (int32_t)CALL(NumberFont_MeasureWidth, self, a4, a5, a6);
    int32_t nx = x + w / 2;
    int32_t h = (int32_t)CALL(NumberFont_GetHeight, self);
    int32_t ny = y - h / 2;
    return CALL_FAST(AT_NumberFont_Draw, self, (uint32_t)nx, a1, (uint32_t)nx, (uint32_t)ny, a4, a5, a6);
}
