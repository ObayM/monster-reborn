#include "../decomp.h"

/* stores three color bytes into offsets 2, 1, and 0 of a struct */
GAME_FN(0x4db580, THISCALL, void, Pixel24_SetReversed, (uint8_t *self, uint8_t a, uint8_t b, uint8_t c)) {
    self[2] = a;
    self[1] = b;
    self[0] = c;
}
