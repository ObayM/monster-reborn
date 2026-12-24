#include "../decomp.h"

/* byte getter at offset 0x5 */
GAME_FN(0x412040, THISCALL, uint8_t, GetFlag_412040, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x5);
}
