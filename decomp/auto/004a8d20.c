#include "../decomp.h"

/* writes the two dwords at offsets 0x10 and 0x14 of the object into the two output pointers */
GAME_FN(0x4a8d20, THISCALL, void, Display_GetSize, (void *self, uint32_t *out1, uint32_t *out2)) {
    *out1 = FIELD(uint32_t, self, 0x10);
    *out2 = FIELD(uint32_t, self, 0x14);
}
