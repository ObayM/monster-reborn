#include "../types/number_font.h"

/* draws a value centred on the given position */
GAME_FN(0x480690, THISCALL, uint32_t, NumberFont_DrawCentered, (NumberFont *self, uint32_t target, int32_t x, int32_t y, uint32_t value, uint32_t plus, uint32_t step)) {
    int32_t center_x = x + (int32_t)CALL(NumberFont_MeasureWidth, self, value, plus, step) / 2;
    int32_t center_y = y - (int32_t)CALL(NumberFont_GetHeight, self) / 2;
    return CALL_FAST(AT_NumberFont_Draw, self, (uint32_t)center_x, target, (uint32_t)center_x, (uint32_t)center_y, value, plus, step);
}
