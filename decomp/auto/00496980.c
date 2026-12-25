#include "../decomp.h"

/* byte getter at offset 0xad */
GAME_FN(0x496980, THISCALL, uint8_t, Canvas_HasAlpha, (uint8_t *self)) {
    return *(uint8_t *)(self + 0xad);
}
