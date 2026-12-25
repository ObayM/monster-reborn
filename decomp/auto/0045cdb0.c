#include "../decomp.h"

/* scalar deleting destructor: run destructor at SharedRef_ReleaseBytes, optionally free object, return this */
GAME_FN(0x45cdb0, THISCALL, uint32_t, SharedRef_DeleteBytes, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_ReleaseBytes, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
