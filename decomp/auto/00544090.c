#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x544090, THISCALL, void *, SharedRef_DeleteArchive, (void *self, uint32_t flags)) {
    CALL(SharedRef_DestructArchive, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
