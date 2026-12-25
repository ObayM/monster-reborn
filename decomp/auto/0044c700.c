#include "../decomp.h"

/* byte getter at offset 0x8 */
GAME_FN(0x44c700, THISCALL, uint8_t, Screen_GetFlag, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x8);
}
