#include "../types/card_info.h"
#include "../types/dialogs.h"

/* lets go of the shared card pictures, then takes the Dialog apart */
GAME_FN(0x441490, THISCALL, uint32_t, DiscardDialog_Destruct, (DiscardDialog *self)) {
    Layout *pictures = &self->dialog.pictures;
    TextLayoutRef *style = (TextLayoutRef *)((uint8_t *)self + 0x48);

    self->card_pictures = ADDR(CardArt_Vtable);
    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        Layout *list = CardArt_FullList;
        if (list) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        list = CardArt_MiniList;
        if (list) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    CALL(String_Tidy, &pictures->name, 1);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &pictures->list.images);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, &pictures->list);

    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    char *text = self->dialog.text.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&self->dialog.text);
    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
