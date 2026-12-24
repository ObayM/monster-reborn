#include "../decomp.h"

/* writes two fields of the object (offsets 0x14 and 0x1c) to the given output pointers */
GAME_FN(0x41c050, THISCALL, uint32_t, Object_GetFields_41c050, (void *self, uint32_t *out1, uint32_t *out2)) {
    *out1 = FIELD(uint32_t, self, 0x14);
    *out2 = FIELD(uint32_t, self, 0x1c);
    return FIELD(uint32_t, self, 0x1c);
}
