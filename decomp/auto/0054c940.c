#include "../decomp.h"

/* stores two 32-bit values into fields at offsets 0x124 and 0x128 */
GAME_FN(0x54c940, THISCALL, uint32_t, Movie_SetPosition, (uint8_t *self, uint32_t a, uint32_t b)) {
    FIELD(uint32_t, self, 0x124) = a;
    FIELD(uint32_t, self, 0x128) = b;
    return a;
}
