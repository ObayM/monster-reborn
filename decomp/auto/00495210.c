#include "../types/asset_list.h"

/* scalar deleting destructor for an object holding an owned pointer */
GAME_FN(0x495210, THISCALL, void *, OwnedArray_DeleteMusic, (OwnedArray *self, uint32_t flags)) {
    void *data = self->data;
    self->vtbl = ADDR(OwnedArray_MusicVtable);
    if (data != NULL && self->owns != 0) {
        CALL(Mem_Free, data);
        self->owns = 0;
    }
    self->data = NULL;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
