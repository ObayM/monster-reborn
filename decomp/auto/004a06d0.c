#include "../types/asset_list.h"

/* destructor for an owned row array: frees the rows when it owns them, and itself when asked */
GAME_FN(0x4a06d0, THISCALL, uint32_t, OwnedArray_DeleteRows, (OwnedArray *self, uint32_t flags)) {
    void *rows = self->data;

    self->vtbl = ADDR(OwnedArray_RowsVtable);

    if (rows != NULL && self->owns != 0) {
        CALL(Mem_Free, rows);
        self->owns = 0;
    }

    self->data = NULL;

    if (flags & 1) {
        CALL(Mem_Free, self);
    }

    return (uint32_t)self;
}
