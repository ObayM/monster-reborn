#include "../types/std.h"

/* scalar deleting destructor: destroys the object, frees it when the flags byte has bit 0 set */
GAME_FN(0x54db50, THISCALL, SharedRef *, SurfaceFactoryRef_Delete, (SharedRef *self, uint32_t flags)) {
    CALL(SurfaceFactoryRef_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
