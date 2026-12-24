#include "../decomp.h"

/* stores two 32-bit values into fields of the object */
GAME_FN(0x447a90, THISCALL, uint32_t, Object_SetFields_447a90, (uint32_t *self, uint32_t a, uint32_t b)) {
    FIELD(uint32_t, self, 0xb0) = a;
    FIELD(uint32_t, self, 0xb8) = b;
    return a;
}
