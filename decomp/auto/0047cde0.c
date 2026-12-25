#include "../decomp.h"

/* runs a base-class routine on this, then optionally frees this via the scalar deleting destructor helper */
GAME_FN(0x47cde0, THISCALL, uint32_t, AlbumCardInfo_Delete, (uint32_t self, uint32_t flags)) {
    CALL(AlbumCardInfo_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
