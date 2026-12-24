#include "../decomp.h"

/* returns the difference between two 32-bit fields at offsets 0x68 and 0x6c */
GAME_FN(0x563120, THISCALL, uint32_t, sub_563120, (void *self)) {
    return FIELD(uint32_t, self, 0x68) - FIELD(uint32_t, self, 0x6c);
}
