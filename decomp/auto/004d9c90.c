#include "../decomp.h"

/* stores three byte values into the object's first three fields */
GAME_FN(0x4d9c90, THISCALL, void, Pixel24_Set, (uint8_t *self, uint8_t a, uint8_t b, uint8_t c)) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
}
