#include "../types/card_info.h"
#include "../types/dialogs.h"

/* tears down the subobjects and resets their vtables */
GAME_FN(0x440bd0, THISCALL, uint32_t, CoinDialog_Destruct, (CoinDialog *self)) {
    uint32_t text = (uint32_t)(uintptr_t)self->coins.name.text;
    if (text != 0) {
        uint32_t users = text - 1;
        uint8_t count = *(uint8_t *)(uintptr_t)users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *(uint8_t *)(uintptr_t)users = (uint8_t)(count - 1);
        }
    }

    self->coins.name.text = NULL;
    self->coins.name.length = 0;
    self->coins.name.room = 0;

    Layout *coins = &self->coins;
    coins->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), coins, 0x7fffffff);

    uint8_t *last = coins->list.images.last;
    uint8_t *first = coins->list.images.first;
    Vector *coin_images = &coins->list.images;
    CALL(OwnVec_Erase, coin_images, first, last);
    CALL(OwnVec_Clear, coin_images);
    CALL(AssetList_Destruct, coins);

    Layout *pictures = &self->dialog.pictures;
    CALL(String_Tidy, &pictures->name, 1);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    Vector *picture_images = &pictures->list.images;
    CALL(OwnVec_DeleteAll, picture_images);
    CALL(OwnVec_Clear, picture_images);
    CALL(AssetList_Destruct, pictures);

    TextLayoutRef *style = &FIELD(TextLayoutRef, self, 0x48);
    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, &self->dialog.text, 1);
    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
