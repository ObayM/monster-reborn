#include "../decomp.h"

/* reads two dwords at offsets 0xb0 and 0xb8 of this and stores them through the two output pointers */
GAME_FN(0x447ab0, THISCALL, uint32_t, Button_GetOffset, (void *self, uint32_t *out1, uint32_t *out2)) {
    uint32_t v1 = FIELD(uint32_t, self, 0xb0);
    uint32_t v2 = FIELD(uint32_t, self, 0xb8);
    *out1 = v1;
    *out2 = v2;
    return v2;
}
