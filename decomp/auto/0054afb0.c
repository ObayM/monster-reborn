#include "../decomp.h"

/* byte getter at offset 0x5 */
GAME_FN(0x54afb0, THISCALL, uint8_t, Mouse_IsLeftDown, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x5);
}
