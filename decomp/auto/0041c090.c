#include "../decomp.h"

/* copies two fields from this into two output pointers (returns the second field) */
GAME_FN(0x41c090, THISCALL, uint32_t, Control_GetPosition, (void *self, uint32_t *out1, uint32_t *out2)) {
    *out1 = FIELD(uint32_t, self, 0x18);
    *out2 = FIELD(uint32_t, self, 0x20);
    return FIELD(uint32_t, self, 0x20);
}
