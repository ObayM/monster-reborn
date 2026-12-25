#include "../decomp.h"

/* byte getter at offset 0x78 */
GAME_FN(0x41ad10, THISCALL, uint8_t, Surface_HasAlpha, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x78);
}
