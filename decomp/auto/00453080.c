#include "../types/image_list.h"

GAME_FN(0x453080, THISCALL, uint32_t, DisableEffect_Destruct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x18);

    char *text = layout->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&layout->name);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);

    /* the images vector's destructor, written out */
    Vector *images = &layout->list.images;
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    for (uint8_t *image = first; image != last; image += sizeof(OwnedPtr)) {
        CALL(OwnedPtr_Delete, image, 0);
    }
    images->last = first;
    for (uint8_t *image = images->first; image != first; image += sizeof(OwnedPtr)) {
        CALL(OwnedPtr_Delete, image, 0);
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}
