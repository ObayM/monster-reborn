#include "../decomp.h"

/* initializes a base subobject, then conditionally frees the object */
GAME_FN(0x40eb10, THISCALL, uint32_t, sub_40eb10, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Release_40ea20, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
