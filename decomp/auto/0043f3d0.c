#include "../types/card_info.h"

/* tears a dialog down: its pictures, text style, text and finally the popup base */
GAME_FN(0x43f3d0, THISCALL, uint32_t, Dialog_Destruct, (Dialog *self)) {
    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    /* the text style sits at 0x48, right before its SharedRef at 0x4c */
    TextLayoutRef *style = &FIELD(TextLayoutRef, self, 0x48);
    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    if (self->text.text) {
        uint8_t *users = (uint8_t *)self->text.text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->text);

    self->popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
