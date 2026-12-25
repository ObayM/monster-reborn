#include "../types/screen_effect.h"

/* frees the layout's name and pictures, then gives up the shared card art lists if this was the last user */
GAME_FN(0x4523c0, THISCALL, uint32_t, FusionEffect_Destruct, (FusionEffect *self)) {
    /* the name's destructor, which the compiler wrote out here */
    uint8_t *name_text = (uint8_t *)FIELD(uint32_t, self, 0xb8);
    if (name_text != NULL) {
        uint8_t users = name_text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            name_text[-1] = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xbc) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;

    Layout *pictures = &self->pictures;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    FIELD(uint32_t, self, 0x34) = ADDR(CardArt_Vtable);

    uint32_t remaining = CardArt_Users - 1;
    CardArt_Users = remaining;
    if (remaining == 0) {
        if (CardArt_FullList != NULL) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList != NULL) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    return CALL(ScreenObject_Destruct, self);
}
