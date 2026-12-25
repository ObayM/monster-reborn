/* Message with a row of buttons */
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/keys.h"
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

GAME_DELETE(0x43ffb0, ChoiceDialog_Delete, ChoiceDialog_Destruct)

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

/* clears the selection, then aims the mouse helper at the first button's position */
GAME_FN(0x440170, THISCALL, uint32_t, ChoiceDialog_PointAtButton, (ChoiceDialog *self)) {
    uint32_t *pos_x = (uint32_t *)((uint8_t *)guest_frame() + 4);
    uint32_t *pos_y = (uint32_t *)((uint8_t *)guest_frame() + 8);

    self->selected = 0;

    DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)->obj;
    VCALL(button, CONTROL_GET_POSITION, pos_x, pos_y);

    return CALL(PointerGlide_Start, Pointer_Object,
                self->dialog.popup.x + *pos_x, self->dialog.popup.y + *pos_y);
}

/* closes with the selected answer on cancel, otherwise follows the button the mouse is over */
GAME_FN(0x4401c0, THISCALL, uint32_t, ChoiceDialog_HandleInput, (ChoiceDialog *self, void *input)) {
    if (self->auto_answer >= 0) {
        uint32_t confirmed = CALL_THIS(*(uint32_t *)(*(uint32_t *)input + 0x34), input);
        if ((confirmed & 0xff) == 0)
            confirmed = CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL);
        if ((confirmed & 0xff) != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)input + 0x18), input);
            CALL(Popup_Close, self, self->auto_answer);
            return CALL(Sound_PlayMenu, 2);
        }
    }

    int32_t count = self->count;
    for (int32_t i = 0; i < count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
        VCALL(button, CONTROL_UPDATE);

        button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
        if (button->hover_time != 0)
            self->selected = i;

        count = self->count;
    }
    return (uint32_t)count;
}

/* true while no button is still animating a press */
GAME_FN(0x440260, THISCALL, uint8_t, ChoiceDialog_IsIdle, (ChoiceDialog *self)) {
    int32_t count = self->count;
    if (count > 0) {
        SharedRef *refs = (SharedRef *)self->buttons.first;
        for (int32_t i = 0; i < count; i++) {
            DialogButton *button = (DialogButton *)refs[i].obj;
            if (button->press_time != 0)
                return 0;
        }
    }
    return 1;
}

/* moves the choice cursor with up and down, and answers when a highlighted button is confirmed */
GAME_FN(0x4402a0, THISCALL, void, ChoiceDialog_Update, (ChoiceDialog *self)) {
    int32_t i;

    CALL(Popup_UpdateFade, self);

    if (self->dialog.popup.done != 0) {
        return;
    }
    if (self->dialog.popup.fade != 0) {
        return;
    }

    /* the text style object embedded at 0x48, its layout is not worked out */
    uint32_t style_vtable = FIELD(uint32_t, self, 0x48);
    CALL_THIS(*(uint32_t *)(style_vtable + 0x10), (uint8_t *)self + 0x48, 0xffffffff);

    for (i = 0; i < self->count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
        VCALL(button, CONTROL_SET_ORIGIN, self->dialog.popup.x, self->dialog.popup.y);
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_UP) != 0) {
        int32_t selected = self->selected;

        if (selected > 0) {
            selected--;
        }
        self->selected = selected;

        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[selected].obj;
        VCALL(button, CONTROL_GET_POSITION, frame + 0x10, frame + 0x14);

        uint32_t x = self->dialog.popup.x + *(uint32_t *)(frame + 0x10);
        uint32_t y = self->dialog.popup.y + *(uint32_t *)(frame + 0x14);
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_DOWN) != 0) {
        int32_t selected = self->selected;

        if (selected < self->count - 1) {
            selected++;
        }
        self->selected = selected;

        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[selected].obj;
        VCALL(button, CONTROL_GET_POSITION, frame + 0x14, frame + 0x10);

        uint32_t x = self->dialog.popup.x + *(uint32_t *)(frame + 0x14);
        uint32_t y = self->dialog.popup.y + *(uint32_t *)(frame + 0x10);
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }

    for (i = 0; i < self->count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;

        if (button->hover_time != 0) {
            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
                button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
                CALL(DialogButton_Press, button);
                break;
            }
        }
    }

    for (i = 0; i < self->count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;

        if (button->pressed != 0) {
            self->dialog.popup.done = 1;
            self->dialog.popup.answer = i;
            CALL(Sound_PlayMenu, 1);
        }
    }
}

/* lets the scene draw it while it fades, otherwise draws the buttons and the text on top of the dialog */
GAME_FN(0x440470, THISCALL, uint32_t, ChoiceDialog_Draw, (ChoiceDialog *self, uint32_t target)) {
    uint32_t *vtable = *(uint32_t **)self;

    if (self->dialog.popup.fade != 0) {
        return CALL_THIS(vtable[0x34 / 4], self, target);
    }

    CALL_THIS(vtable[0x30 / 4], self, target, self->dialog.popup.x, self->dialog.popup.y, 0);

    if (self->count > 0) {
        SharedRef *buttons = (SharedRef *)self->buttons.first;
        for (int32_t i = 0; i < self->count; i++) {
            DialogButton *button = (DialogButton *)buttons[i].obj;
            VCALL(button, CONTROL_DRAW, target);
        }
    }

    return CALL(Dialog_DrawText, self, target);
}
