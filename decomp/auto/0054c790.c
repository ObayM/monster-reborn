#include "../decomp.h"

/* compares a byte field; if different, updates it and returns 0, otherwise returns 1 */
GAME_FN(0x54c790, THISCALL, uint32_t, Movie_SetModeByte, (uint8_t *self, uint32_t value)) {
    uint8_t v = (uint8_t)value;
    if (FIELD(uint8_t, self, 0x178) == v) {
        return 1;
    }
    FIELD(uint8_t, self, 0x178) = v;
    return 0;
}
