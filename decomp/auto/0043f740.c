#include "../types/card_info.h"
#include "../types/dialogs.h"

/* a dialog with a text and two buttons, closed at once when the mouse is already held down */
GAME_FN(0x43f740, THISCALL, uint32_t, YesNoDialog_Construct, (YesNoDialog *self, uint32_t text_id)) {
    CALL(ScreenObject_Construct, self, 1);
    Popup *popup = &self->dialog.popup;
    popup->vtbl = ADDR(Popup_Vtable);
    popup->answer = 0;
    popup->dragging = 0;
    popup->done = 0;
    popup->layer = 0x700;
    popup->fade = 0x100;
    self->dialog.text.alloc = (uint8_t)text_id;
    CALL(String_Tidy, &self->dialog.text, 0);
    CALL(TextStyle_ConstructHolder, &FIELD(TextLayoutRef, self, 0x48));
    CALL(Layout_Construct, &self->dialog.pictures);
    popup->vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 2);
    CALL(DialogButton_Construct, &self->yes, 1, 0);
    CALL(DialogButton_Construct, &self->no, 2, 0);
    popup->vtbl = ADDR(YesNoDialog_Vtable);

    VCALL(&self->yes, CONTROL_SET_ORIGIN, popup->x, popup->y);
    VCALL(&self->no, CONTROL_SET_ORIGIN, popup->x, popup->y);
    VCALL(&self->yes, CONTROL_SET_POSITION, 0, popup->height / 2);
    VCALL(&self->no, CONTROL_SET_POSITION, 0, popup->height / 2);

    if ((uint8_t)VCALL(Mouse_Object, 8)) {
        CALL(Popup_Close, self, 0);
        popup->active = 0;
    }
    return (uint32_t)self;
}
