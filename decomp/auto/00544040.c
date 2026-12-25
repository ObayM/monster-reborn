#include "../types/asset_list.h"

/* releases the optional owned pointer and optionally deletes the object itself */
GAME_FN(0x544040, THISCALL, void *, OwnedArray_DeleteArchiveEntries, (OwnedArray *self, uint32_t flags)) {
    void *data = self->data;
    self->vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    if (data != NULL && self->owns != 0) {
        CALL(Mem_Free, data);
        self->owns = 0;
    }
    self->data = NULL;
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
