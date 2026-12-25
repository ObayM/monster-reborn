#include "../decomp.h"

/* returns total width of the decimal digits of a number (each digit costs `step`), plus one extra step when the flag is set and field+8 >= 12 */
GAME_FN(0x480230, THISCALL, int32_t, NumberFont_MeasureWidth, (uint32_t self, int32_t value, uint32_t flag, int32_t step)) {
    int32_t total = 0;
    if (step == 0) {
        step = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    }
    do {
        total += step;
        value = value / 10;
    } while (value != 0);
    if (FIELD(int32_t, self, 8) >= 12 && (uint8_t)flag != 0) {
        total += step;
    }
    return total;
}
