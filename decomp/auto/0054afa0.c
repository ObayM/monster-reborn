#include "../decomp.h"

/* byte getter at offset 0x4 */
GAME_FN(0x54afa0, THISCALL, uint8_t, Mouse_IsRightDown, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x4);
}
