#include "../decomp.h"

/* byte getter at offset 0x8 */
GAME_FN(0x44c700, THISCALL, uint8_t, GetFlag_44c700, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x8);
}
