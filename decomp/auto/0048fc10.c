#include "../types/music.h"

/* scalar deleting destructor */
GAME_FN(0x48fc10, THISCALL, StreamBuffer *, StreamBuffer_DeleteBase, (StreamBuffer *self, uint32_t flags)) {
    self->vtbl = ADDR(StreamBuffer_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
