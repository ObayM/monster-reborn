#include "../decomp.h"

/* scalar deleting destructor: runs destructor, optionally frees the object */
GAME_FN(0x546d00, THISCALL, uint32_t, PictureFactory_Delete, (uint8_t *self, uint8_t flags)) {
    CALL(PictureFactory_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return (uint32_t)self;
}
