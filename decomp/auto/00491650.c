#include "../decomp.h"

/* scalar deleting destructor: sets the vtable and frees the object when the delete flag is set */
GAME_FN(0x491650, THISCALL, void *, AudioReader_DeleteBase, (void *self, uint8_t flags)) {
    *(uint32_t *)self = ADDR(AudioReader_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
