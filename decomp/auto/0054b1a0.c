#include "../decomp.h"

/* byte getter at offset 0xd */
GAME_FN(0x54b1a0, THISCALL, uint8_t, GetFlag_54b1a0, (uint8_t *self)) {
    return *(uint8_t *)(self + 0xd);
}
