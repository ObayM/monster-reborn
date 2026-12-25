#include "../decomp.h"

/* scalar deleting destructor: runs the class destructor, frees the object if flags & 1, returns this */
GAME_FN(0x41afa0, THISCALL, uint32_t, TextLayoutRef_Delete, (void *self, uint8_t flags)) {
    CALL(TextLayoutRef_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
