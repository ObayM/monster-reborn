#include "../types/asset_list.h"
#include "../types/image_list.h"

/* The picture with this number, loading it first if needed. */
GAME_FN(0x417f40, THISCALL, uint32_t, ImageList_Get, (ImageList *self, uint32_t index)) {
    /* the loader may store the clamped index back, so read it again after the call */
    volatile uint32_t *slot = &index;
    uint32_t *loader = (uint32_t *)self->ref.obj;
    VCALL(loader, ASSETLIST_LOAD_FROM_FILE, &index);
    VCALL(self, ASSETLIST_USE, *slot, 0xffffffff);
    FIELD(uint32_t *, self, 0x28)[*slot] = 0;
    return ((uint32_t *)self->images.first)[*slot * 2 + 1];
}
