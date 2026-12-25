#include "../types/asset_list.h"

/* initializes an object's embedded members and allocates its shared tag object */
GAME_FN(0x549520, THISCALL, uint32_t *, AssetList_Construct, (AssetList *self)) {
    self->loaded.vtbl = ADDR(OwnedArray_MusicVtable);
    self->loaded.data = NULL;
    self->loaded.owns = 0;

    self->priority.vtbl = ADDR(IntArray_Vtable);
    self->priority.data = NULL;
    self->priority.owns = 0;

    self->age.vtbl = ADDR(IntArray_Vtable);
    self->age.data = NULL;
    self->age.owns = 0;

    self->file_entries.vtbl = ADDR(EntryArray_Vtable);
    self->file_entries.data = NULL;
    self->file_entries.owns = 0;

    self->file_names.vtbl = ADDR(NameArray_Vtable);
    self->file_names.data = NULL;
    self->file_names.owns = 0;

    self->tag.vtbl = ADDR(ImageRef_Vtable);
    self->tag.obj = NULL;
    self->tag.next = NULL;
    self->tag.prev = NULL;

    self->vtbl = ADDR(AssetList_Vtable);
    self->count = 0;
    self->can_refill = 1;

    uint32_t tag_object = CALL(Mem_Alloc, 4);
    if (tag_object != 0) {
        *(uint32_t *)tag_object = ADDR(AssetListTag_Vtable);
    }

    VCALL(&self->tag, 0x04);

    if (tag_object != 0) {
        self->tag.obj = (void *)tag_object;
        self->tag.prev = &self->tag;
        self->tag.next = &self->tag;
    }

    return (uint32_t *)self;
}
