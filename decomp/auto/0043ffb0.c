#include "../decomp.h"

/* destructor-style method: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x43ffb0, THISCALL, uint32_t, Object_DestroyMaybe_43ffb0, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x440020, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
