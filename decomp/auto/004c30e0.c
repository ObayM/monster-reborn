#include "../decomp.h"

/* initializes a 4-byte struct from three byte arguments, zeroing the last byte */
GAME_FN(0x4c30e0, THISCALL, void, Pixel32_SetNoAlpha, (uint8_t *self, uint8_t a, uint8_t b, uint8_t c)) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
    self[3] = 0;
}
