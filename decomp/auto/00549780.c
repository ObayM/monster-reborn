#include "../types/asset_list.h"

/* releases a buffer the array owns and clears the pointer */
static void OwnedArray_Free(OwnedArray *array) {
    if (array->data != NULL && array->owns) {
        CALL(Mem_Free, array->data);
        array->owns = 0;
    }
    array->data = NULL;
}

/* frees the loaded, priority and age buffers when the list owns them */
GAME_FN(0x549780, THISCALL, void, AssetList_FreeArrays, (AssetList *self)) {
    OwnedArray_Free(&self->loaded);
    OwnedArray_Free(&self->priority);
    OwnedArray_Free(&self->age);
}
