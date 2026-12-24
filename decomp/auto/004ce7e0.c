#include "../decomp.h"

/* stores three values into the object at offsets 0, 4 and 8; returns the object */
GAME_FN(0x4ce7e0, THISCALL, void *, Triple_Set_4ce7e0, (uint32_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    self[0] = a;
    self[1] = b;
    self[2] = c;
    return self;
}
