#include "../types/screen_effect.h"

/* Destructor: gives back the card art, the canvas and the loaded effect pictures */
GAME_FN(0x450910, THISCALL, uint32_t, ShowCardEffect_Destruct, (ShowCardEffect *self)) {
    self->art.vtbl = ADDR(CardArt_Vtable);

    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count == 0) {
        Layout *list = CardArt_FullList;
        if (list != NULL) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        list = CardArt_MiniList;
        if (list != NULL) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    CALL(Surface_Destruct, &self->activate.canvas);

    char *text = self->activate.pictures.name.text;
    if (text != NULL) {
        uint8_t shares = *(uint8_t *)(text - 1);
        if (shares == 0 || shares == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = shares - 1;
        }
    }
    self->activate.pictures.name.text = NULL;
    self->activate.pictures.name.length = 0;
    self->activate.pictures.name.room = 0;

    self->activate.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->activate.pictures.list, 0x7fffffff);

    Vector *images = &self->activate.pictures.list.images;
    uint8_t *first = images->first;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, images->last);
    images->last = first;
    for (uint8_t *it = images->first; it != first; it += 8) {
        CALL(OwnedPtr_Delete, (OwnedPtr *)it, 0);
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &self->activate.pictures.list);
    return CALL(ScreenObject_Destruct, self);
}
