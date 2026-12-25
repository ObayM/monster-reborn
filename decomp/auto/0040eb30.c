#include "../types/image_list.h"

/* destroys every picture the list owns, then the base asset list */
GAME_FN(0x40eb30, THISCALL, uint32_t, ImageList_Destruct, (ImageList *self)) {
    uint8_t *first, *last, *entry;
    self->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self, 0x7fffffff);
    first = self->images.first;
    last = self->images.last;
    for (entry = first; entry != last; entry += 8) {
        CALL(OwnedPtr_Destruct, entry);
    }
    self->images.last = first;
    for (entry = self->images.first; entry != first; entry += 8) {
        CALL(OwnedPtr_Destruct, entry);
    }
    CALL(Mem_Free, self->images.first);
    self->images.first = 0;
    self->images.last = 0;
    self->images.end = 0;
    return CALL(AssetList_Destruct, self);
}
