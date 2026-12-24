#include "../decomp.h"

/* byte getter at offset 0x2c */
GAME_FN(0x494d40, THISCALL, uint8_t, GetFlag_494d40, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x2c);
}
