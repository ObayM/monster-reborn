#include "../decomp.h"

/* destructor-style method: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x43ffb0, THISCALL, uint32_t, Object_DestroyMaybe, (uint32_t self, uint32_t flags)) {
    CALL(Object_Cleanup_440020, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
