#include "../types/card_info.h"
#include "../types/dialogs.h"

/* Destroys the dialog: releases its embedded arrays, vectors, shared reference and string, then calls the base destructor. */
GAME_FN(0x4406a0, THISCALL, uint32_t, PositionDialog_Destruct, (PositionDialog *self)) {
    CALL(Array_DestructEach, self->cards, 0xb8, 2, AT_CardView_Destruct);

    CALL(String_Tidy, &self->dialog.pictures.name, 1);

    self->dialog.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->dialog.pictures.list, 0x7fffffff);

    CALL(OwnVec_DeleteAll, &self->dialog.pictures.list.images);
    CALL(OwnVec_Clear, &self->dialog.pictures.list.images);
    CALL(AssetList_Destruct, &self->dialog.pictures.list);

    /* the name layout's shared reference and vtable; Dialog.text_style sits three bytes early in the header */
    TextLayoutRef *name_style = &FIELD(TextLayoutRef, self, 0x48);
    name_style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &name_style->layout);
    name_style->layout.vtbl = ADDR(BaseRef_Vtable);
    name_style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    uint32_t text = (uint32_t)self->dialog.text.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t user_count = *users;
        if (user_count == 0 || user_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(user_count - 1);
        }
    }

    self->dialog.text.text = NULL;
    self->dialog.text.length = 0;
    self->dialog.text.room = 0;

    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
