#include "../decomp.h"

/* stores two 32-bit values at +0x44 and +0x48 */
GAME_FN(0x5451e0, THISCALL, void, Font_SetOffset, (uint32_t *self, uint32_t a, uint32_t b)) {
    self[0x44 / 4] = a;
    self[0x48 / 4] = b;
}
