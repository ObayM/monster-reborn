#include "../types/image_list.h"
#include "../pictures.h"

/* Releases the label's text and picture list, then tears down the base objects. */
GAME_FN(0x456240, THISCALL, uint32_t, LayerLabel_Destruct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x18);
    if (layout->name.text) {
        uint8_t *users = (uint8_t *)layout->name.text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &layout->list, 0x7fffffff);

    Vector *images = &layout->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *picture = first; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = (uint8_t *)first;
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != first; picture++)
        CALL(OwnedPtr_Delete, picture, 0);

    CALL(Mem_Free, FIELD(uint32_t, images, 4));
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &layout->list);
    return CALL(ScreenObject_Destruct, self);
}
