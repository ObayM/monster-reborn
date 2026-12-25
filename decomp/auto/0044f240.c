#include "../types/screen_effect.h"

/* destructor: frees the card art and the layout's name string, empties the layout's picture list, then the base classes */
GAME_FN(0x44f240, THISCALL, uint32_t, SetEffect_Destruct, (SetEffect *self)) {
    Layout *pictures = &self->pictures;
    Vector *images = &pictures->list.images;
    char *text;
    uint8_t users;
    OwnedPtr *first;
    OwnedPtr *last;
    OwnedPtr *slot;

    CALL(CardArt_Destruct, &self->art);

    text = pictures->name.text;
    if (text != NULL) {
        users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    pictures->name.text = NULL;
    pictures->name.length = 0;
    pictures->name.room = 0;
    pictures->list.vtbl = ADDR(ImageList_Vtable);

    /* slot 0x14 of ImageList_Vtable: drop every loaded picture (the list is asked for room it can never have) */
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    first = (OwnedPtr *)images->first;
    last = (OwnedPtr *)images->last;
    for (slot = first; slot != last; slot += 1) {
        CALL(OwnedPtr_Delete, slot, 0);
    }
    images->last = (uint8_t *)first;

    slot = (OwnedPtr *)images->first;
    while (slot != first) {
        CALL(OwnedPtr_Delete, slot, 0);
        slot += 1;
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &pictures->list);
    return CALL(ScreenObject_Destruct, self);
}
