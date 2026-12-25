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

/* destroys the buttons, then the dialog's pictures, text style, text and popup base */
GAME_FN(0x440020, THISCALL, uint32_t, ChoiceDialog_Destruct, (ChoiceDialog *self)) {
    SharedRef *button = (SharedRef *)self->buttons.first;
    SharedRef *end = (SharedRef *)self->buttons.last;
    for (; button != end; button++)
        VCALL(button, 0, 0);
    CALL(Mem_Free, self->buttons.first);
    self->buttons.first = NULL;
    self->buttons.last = NULL;
    self->buttons.end = NULL;

    Dialog *dialog = &self->dialog;
    CALL(String_Tidy, &FIELD(String, self, 0xd8), 1);
    Layout *pictures = &dialog->pictures;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&pictures->list, 0x14, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &pictures->list.images);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, &pictures->list);

    TextLayoutRef *style = &FIELD(TextLayoutRef, dialog, 0x48);
    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    release_string(&dialog->text);
    dialog->popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
