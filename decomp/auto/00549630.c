#include "../types/asset_list.h"

/* volatile accesses, kept because the shared ref ring is read and written in a fixed order */
static uint32_t Load32Volatile(const void *p) {
    return *(const volatile uint32_t *)p;
}
static void Store32Volatile(void *p, uint32_t value) {
    *(volatile uint32_t *)p = value;
}

/* frees an owned array's buffer if it owns one and clears the pointer, resetting its vtable */
static void AssetList_ClearArray(OwnedArray *array, uint32_t vtable, int is_strings) {
    void *data = array->data;
    array->vtbl = vtable;
    if (data != NULL && array->owns) {
        if (is_strings)
            CALL(String_DeleteArray, data, 3);
        else
            CALL(Mem_Free, data);
        array->owns = 0;
    }
    array->data = NULL;
}

/* destructor: resets vtables and releases the owned buffers and shared ref in reverse order */
GAME_FN(0x549630, THISCALL, void, AssetList_Destruct, (AssetList *self)) {
    self->vtbl = ADDR(AssetList_Vtable);
    CALL(AssetList_FreeArrays, self);

    SharedRef *ref = &self->tag;
    ref->vtbl = ADDR(ImageRef_Vtable);
    SharedRef *next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, 1);
            }
        } else {
            SharedRef *prev = ref->prev;
            Store32Volatile(&next->prev, (uint32_t)prev);
            prev = (SharedRef *)Load32Volatile(&ref->prev);
            next = (SharedRef *)Load32Volatile(&ref->next);
            Store32Volatile(&prev->next, (uint32_t)next);
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);

    AssetList_ClearArray(&self->file_names, ADDR(NameArray_Vtable), 1);
    AssetList_ClearArray(&self->file_entries, ADDR(EntryArray_Vtable), 0);
    AssetList_ClearArray(&self->age, ADDR(IntArray_Vtable), 0);
    AssetList_ClearArray(&self->priority, ADDR(IntArray_Vtable), 0);
    AssetList_ClearArray(&self->loaded, ADDR(OwnedArray_MusicVtable), 0);
}
