#include "../decomp.h"

/* runs the object's destructor body, then frees it if the deleting flag is set */
GAME_FN(0x440670, THISCALL, uint32_t, Object_Destruct_440670, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x4406a0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
