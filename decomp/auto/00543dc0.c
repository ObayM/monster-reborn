#include "../types/asset_list.h"

/* drops an OwnedArray's data, keeping it if the array doesn't own its memory */
GAME_FN(0x543dc0, THISCALL, uint32_t, OwnedArray_DestructArchiveEntries, (OwnedArray *self)) {
    uint32_t data = (uint32_t)self->data;
    self->vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    if (data != 0 && self->owns != 0) {
        data = CALL_THIS(AT_Mem_Free, self, data);
        self->owns = 0;
    }
    self->data = NULL;
    return data;
}
