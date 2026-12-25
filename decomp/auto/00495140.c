#include "../types/asset_list.h"

/* resets an object's vtable and releases its owned sub-object if flagged */
GAME_FN(0x495140, THISCALL, void, OwnedArray_DestructMusic, (OwnedArray *self)) {
    void *data = self->data;
    self->vtbl = ADDR(OwnedArray_MusicVtable);
    if (data != NULL && self->owns != 0) {
        CALL(Mem_Free, data);
        self->owns = 0;
    }
    self->data = NULL;
}
