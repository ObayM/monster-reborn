#include "../decomp.h"

/* copies two dwords at offsets 0x3c and 0x40 of this into two output pointers */
GAME_FN(0x4a9fb0, THISCALL, void, Surface_GetSize, (uint8_t *self, uint32_t *out1, uint32_t *out2)) {
    *out1 = FIELD(uint32_t, self, 0x3c);
    *out2 = FIELD(uint32_t, self, 0x40);
}
