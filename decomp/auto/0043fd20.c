#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../pictures.h"

/* constructs a choice dialog and fills it with one button per choice */
GAME_FN(0x43fd20, THISCALL, uint32_t, ChoiceDialog_Construct,
        (ChoiceDialog *self, int32_t text_id, int32_t count, int32_t auto_answer)) {
    uint32_t text_width = 0;
    uint32_t text_height = 0;

    CALL(Popup_Construct, self);
    self->dialog.text.alloc = (uint8_t)text_id;
    CALL(String_Tidy, &self->dialog.text, 0);
    CALL(TextStyle_ConstructHolder, &FIELD(TextLayoutRef, self, 0x48));
    CALL(Layout_Construct, &self->dialog.pictures);
    Popup *popup = &self->dialog.popup;
    popup->vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0);
    self->count = count;
    self->auto_answer = auto_answer;
    self->buttons.alloc = (uint8_t)text_id;
    self->buttons.first = NULL;
    self->buttons.last = NULL;
    self->buttons.end = NULL;
    popup->vtbl = ADDR(ChoiceDialog_Vtable);

    if (self->auto_answer >= 0 && (uint8_t)VCALL(Mouse_Object, 8)) {
        CALL(Popup_Close, self, self->auto_answer);
        popup->active = 0;
        return (uint32_t)self;
    }

    uint32_t line = VCALL(&FIELD(TextLayoutRef, self, 0x48), 8);
    PICTURE_SIZE(line, &text_width, &text_height);

    for (int32_t i = 0; i < self->count; i++) {
        uint32_t mem = CALL(Mem_Alloc, 0x38);
        SharedRef ref;
        uint32_t button = mem ? CALL(DialogButton_Construct, mem, 3, i) : 0;

        VCALL(button, CONTROL_SET_ORIGIN, self->dialog.popup.x, self->dialog.popup.y);
        VCALL(button, CONTROL_SET_POSITION, 0,
              text_height + ((i - self->count) * 23 - self->dialog.popup.height / 2) + 14);

        ref.vtbl = ADDR(ButtonRef_Vtable);
        ref.obj = NULL;
        ref.next = NULL;
        ref.prev = NULL;
        VCALL(&ref, 4);
        if (button) {
            ref.obj = (void *)button;
            ref.next = &ref;
            ref.prev = &ref;
        }
        CALL(Vector_InsertButtonRefs, &self->buttons, self->buttons.last, 1, &ref);

        ref.vtbl = ADDR(ButtonRef_Vtable);
        if (ref.next) {
            if (ref.next == &ref) {
                if (ref.obj) {
                    VCALL(ref.obj, 0, 1);
                }
            } else {
                ref.next->prev = ref.prev;
                ref.prev->next = ref.next;
            }
            ref.prev = NULL;
            ref.next = NULL;
        }
        ref.obj = NULL;
        ref.vtbl = ADDR(BaseRef_Vtable);
    }

    return (uint32_t)self;
}
