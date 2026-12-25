#include "../decomp.h"

/* byte getter at offset 0xd */
GAME_FN(0x54b1a0, THISCALL, uint8_t, MouseState_IsLeftDown, (uint8_t *self)) {
    return *(uint8_t *)(self + 0xd);
}
