#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the delete flag bit is set */
GAME_FN(0x47d130, THISCALL, uint32_t, AlbumScrollBar_Delete, (void *self, uint32_t flag)) {
    CALL(AlbumScrollBar_Destruct, self);
    if (((uint8_t)flag & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
