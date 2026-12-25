#include "../decomp.h"

/* byte getter at offset 0x1c */
GAME_FN(0x55e080, THISCALL, uint8_t, Sound_IsLooping, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x1c);
}
