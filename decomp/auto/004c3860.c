#include "../decomp.h"

/* sets three color bytes in reverse order and an opaque alpha byte */
GAME_FN(0x4c3860, THISCALL, void, Pixel32_SetReversed, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    self[2] = (uint8_t)a;
    self[1] = (uint8_t)b;
    self[0] = (uint8_t)c;
    self[3] = 0xff;
}
