#include "../decomp.h"

/* returns whether the object's field at 0x4c is nonzero */
GAME_FN(0x41ad00, THISCALL, uint32_t, Object_HasFlag_41ad00, (uint32_t *self)) {
    return FIELD(uint32_t, self, 0x4c) != 0;
}
