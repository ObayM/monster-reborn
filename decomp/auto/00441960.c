#include "../types/card_info.h"
#include "../types/dialogs.h"

static void release_string(String *s) {
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

/* lets go of the ritual dialog's icons, then the dialog's pictures, text style, text and popup base */
GAME_FN(0x441960, THISCALL, uint32_t, RitualDialog_Destruct, (RitualDialog *self)) {
    Layout *icons = &self->icons;
    release_string(&icons->name);
    icons->list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&icons->list, 0x14, 0x7fffffff);
    CALL(OwnVec_Erase, &icons->list.images, icons->list.images.first, icons->list.images.last);
    CALL(OwnVec_Clear, &icons->list.images);
    CALL(AssetList_Destruct, icons);

    Dialog *dialog = &self->dialog;
    CALL(String_Tidy, &dialog->pictures.name, 1);
    dialog->pictures.list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&dialog->pictures.list, 0x14, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &dialog->pictures.list.images);
    CALL(OwnVec_Clear, &dialog->pictures.list.images);
    CALL(AssetList_Destruct, &dialog->pictures.list);

    TextLayoutRef *style = &FIELD(TextLayoutRef, dialog, 0x48);
    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, &dialog->text, 1);
    dialog->popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
