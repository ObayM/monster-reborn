#include "../decomp.h"

/* returns true when the byte at this+0x3c4 is zero */
GAME_FN(0x459590, THISCALL, uint32_t, TextLayout_IsNotParsing, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x3c4) == 0;
}
