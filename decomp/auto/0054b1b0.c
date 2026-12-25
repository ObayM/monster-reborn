#include "../decomp.h"

/* copies three fields of the object into caller-supplied out pointers; returns 0 */
GAME_FN(0x54b1b0, THISCALL, uint32_t, MouseState_Get, (void *self, uint32_t *out1, uint32_t *out2, uint32_t *out3)) {
    *out1 = FIELD(uint32_t, self, 0x14);
    *out2 = FIELD(uint32_t, self, 0x18);
    *out3 = FIELD(uint32_t, self, 0x10);
    return 0;
}
