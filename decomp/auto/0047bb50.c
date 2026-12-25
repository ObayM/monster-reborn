#include "../decomp.h"

/* keeps the first argument at 0x3c8 */
GAME_FN(0x47bb50, THISCALL, uint32_t, JapaneseText_SetValue3c8, (uint8_t *self, uint32_t value, uint32_t b, uint32_t c))
{
    return FIELD(uint32_t, self, 0x3c8) = value;
}
