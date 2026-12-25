#include "../decomp.h"

/* scalar deleting destructor: runs the destructor body, frees the object if bit 0 of flags is set */
GAME_FN(0x477d70, THISCALL, uint32_t, SharedRef_DeleteTile, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructTile, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
