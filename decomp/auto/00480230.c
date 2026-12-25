#include "../types/number_font.h"

/* width of the decimal digits of a number, one digit wider when the caller asks for a sign and the font has one */
GAME_FN(0x480230, THISCALL, int32_t, NumberFont_MeasureWidth, (NumberFont *self, int32_t value, uint32_t with_sign, int32_t step))
{
    int32_t width = 0;
    if (step == 0) {
        step = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    }
    do {
        width += step;
        value /= 10;
    } while (value != 0);
    if (self->columns >= 12 && (uint8_t)with_sign != 0) {
        width += step;
    }
    return width;
}
