#include "../decomp.h"

/* Nearest system palette index. */
GAME_FN(0x4b1140, THISCALL, void, Pixel8_From555, (uint8_t *self, uint16_t *idx)) {
    uint32_t n = *(uint16_t *)idx;
    *self = *(uint8_t *)(0x606e04 + n);
}
