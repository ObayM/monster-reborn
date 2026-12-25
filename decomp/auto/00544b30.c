#include "../decomp.h"

/* stores a 32-bit value at this+0x18 */
GAME_FN(0x544b30, THISCALL, uint32_t, Font_SetColor, (uint32_t *self, uint32_t value)) {
    self[0x18 / 4] = value;
    return value;
}
