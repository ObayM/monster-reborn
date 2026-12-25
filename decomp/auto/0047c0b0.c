#include "../decomp.h"

/* the style lives at offset 0x10 */
GAME_FN(0x47c0b0, THISCALL, uint32_t, JapaneseText_GetStyle, (uint8_t *self)) {
    return (uint32_t)(self + 0x10);
}
