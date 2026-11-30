#include "../decomp.h"

/* initializes a timed/animation range: start time and end equal the given value, current position offset by the base */
GAME_FN(0x5630f0, THISCALL, void, sub_5630f0, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x18) = value;
    FIELD(uint32_t, self, 0x20) = value;
    FIELD(uint32_t, self, 0x0c) = FIELD(uint32_t, self, 0x08) + value;
}
