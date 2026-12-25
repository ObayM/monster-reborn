#include "../types/card_pile.h"

/* Frees the picture layout's name string, clears its image list, and drops the shared card art lists when no one else uses them. */
GAME_FN(0x43dab0, THISCALL, uint32_t, BanishEffect_Destruct, (BanishEffect *self)) {
    Layout *pictures = &self->pictures;

    uint32_t name_text = FIELD(uint32_t, self, 0xa0);
    if (name_text != 0) {
        uint8_t *block = (uint8_t *)name_text - 1;
        uint8_t users = *block;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, block);
        } else {
            *block = (uint8_t)(users - 1);
        }
    }
    pictures->name.text = NULL;
    pictures->name.length = 0;
    pictures->name.room = 0;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    OwnedPtr *last = (OwnedPtr *)pictures->list.images.last;
    OwnedPtr *first = (OwnedPtr *)pictures->list.images.first;
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);
    FIELD(uint32_t, self, 0x1c) = ADDR(CardArt_Vtable);

    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }
    return CALL(ScreenObject_Destruct, self);
}
