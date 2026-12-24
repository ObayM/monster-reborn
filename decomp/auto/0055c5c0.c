#include "../decomp.h"

/* sets a flag to 1 and stores the argument in a field of the object */
GAME_FN(0x55c5c0, THISCALL, uint32_t, Obj_SetFlagAndValue_55c5c0, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x14) = 1;
    FIELD(uint32_t, self, 0x18) = value;
    return value;
}
