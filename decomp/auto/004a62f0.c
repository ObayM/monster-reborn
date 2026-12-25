#include "../decomp.h"

/* scalar deleting destructor: destroys the object, optionally frees its storage */
GAME_FN(0x4a62f0, THISCALL, uint32_t *, Clipper_Delete, (uint32_t *self, uint8_t flags)) {
    CALL(Clipper_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
