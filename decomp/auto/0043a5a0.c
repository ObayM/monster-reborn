#include "../decomp.h"

/* stores two values at offsets 0x2c and 0x30 of this */
GAME_FN(0x43a5a0, THISCALL, void, sub_43a5a0, (uint32_t *self, uint32_t a, uint32_t b)) {
    FIELD(uint32_t, self, 0x2c) = a;
    FIELD(uint32_t, self, 0x30) = b;
}
