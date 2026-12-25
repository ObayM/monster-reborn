#include "../types/bust_up.h"

/* frees the summon cut-in's name string and releases its image list */
GAME_FN(0x414bd0, THISCALL, uint32_t, BustUpSummon_Destruct, (BustUpSummon *self)) {
    ImageList *list = &self->pictures.list;

    char *text = self->pictures.name.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t users_count = *users;
        if (users_count == 0 || users_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(users_count - 1);
        }
    }
    self->pictures.name.text = 0;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint8_t *first = list->images.first;
    uint8_t *last = list->images.last;
    uint8_t *image = first;
    while (image != last) {
        CALL(OwnedPtr_Delete, image, 0);
        image += 8;
    }
    list->images.last = first;

    image = list->images.first;
    while (image != first) {
        CALL(OwnedPtr_Delete, image, 0);
        image += 8;
    }

    CALL(Mem_Free, list->images.first);
    list->images.first = 0;
    list->images.last = 0;
    list->images.end = 0;

    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}
