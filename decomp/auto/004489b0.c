#include "../decomp.h"

/* byte getter at offset 0x18 */
GAME_FN(0x4489b0, THISCALL, uint8_t, GetFlag_4489b0, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x18);
}
