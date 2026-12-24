#include "../decomp.h"

/* stores two values into fields 0xac and 0xb4 of the object */
GAME_FN(0x447a50, THISCALL, uint32_t, sub_447a50, (uint8_t *self, uint32_t a, uint32_t b)) {
    FIELD(uint32_t, self, 0xac) = a;
    FIELD(uint32_t, self, 0xb4) = b;
    return a;
}
