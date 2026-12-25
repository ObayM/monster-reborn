/* Message with yes and no */
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/keys.h"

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

GAME_DELETE(0x43f960, YesNoDialog_Delete, YesNoDialog_Destruct)

/* tears down the object's sub-objects: calls cleanup helpers, restores base vtables and releases a refcounted buffer */
GAME_FN(0x43f980, THISCALL, uint32_t, YesNoDialog_Destruct, (uint8_t *self)) {
    CALL(DialogButton_Destruct, self + 0x120);
    CALL(DialogButton_Destruct, self + 0xe8);
    CALL(String_Tidy, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x5c, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0xb8);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(AssetList_Destruct, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);

    uint32_t text = FIELD(uint32_t, self, 0x38);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* moves the real pointer onto the first button, adding the window's own position */
GAME_FN(0x43faa0, THISCALL, uint32_t, Dialog_PointAtFirstButton, (OkDialog *self)) {
    uint32_t x, y;
    VCALL(&self->ok, CONTROL_GET_POSITION, &x, &y);
    return CALL(PointerGlide_Start, Pointer_Object, self->dialog.popup.x + x, self->dialog.popup.y + y);
}

/* closes the dialog with answer 0 when the controller confirms or cancel is pressed, then updates both buttons */
GAME_FN(0x43faf0, THISCALL, uint32_t, YesNoDialog_HandleInput, (YesNoDialog *self, uint32_t *param)) {
    uint8_t pressed = (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, param, 0), 0x34), param);
    if (pressed == 0) {
        pressed = (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL);
    }
    if (pressed != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, param, 0), 0x18), param);
        CALL(Popup_Close, self, 0);
        CALL(Sound_PlayMenu, 2);
    }
    VCALL(&self->yes, CONTROL_UPDATE);
    return VCALL(&self->no, CONTROL_UPDATE);
}

/* idle once neither button is still playing its press animation */
GAME_FN(0x43fb60, THISCALL, uint32_t, YesNoDialog_IsIdle, (YesNoDialog *self)) {
    return self->yes.press_time == 0 && self->no.press_time == 0;
}

/* places both buttons with the popup once it has faded in, and turns the left and right keys into a pointer glide onto them */
GAME_FN(0x43fb80, THISCALL, void, YesNoDialog_Update, (YesNoDialog *self)) {
    Popup *popup = &self->dialog.popup;

    CALL(Dialog_Update, self);

    if (popup->done != 0) {
        return;
    }
    if (popup->fade != 0) {
        return;
    }

    VCALL(&self->yes, CONTROL_SET_ORIGIN, popup->x, popup->y);
    VCALL(&self->no, CONTROL_SET_ORIGIN, popup->x, popup->y);

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
        uint32_t *offset_x = (uint32_t *)((uint8_t *)guest_frame() + 4);
        uint32_t *offset_y = (uint32_t *)((uint8_t *)guest_frame() + 8);

        VCALL(&self->yes, CONTROL_GET_POSITION, offset_x, offset_y);

        uint32_t x = popup->x + *offset_x;
        uint32_t y = *offset_y + popup->y;

        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0) {
        uint32_t *offset_x = (uint32_t *)((uint8_t *)guest_frame() + 4);
        uint32_t *offset_y = (uint32_t *)((uint8_t *)guest_frame() + 8);

        VCALL(&self->no, CONTROL_GET_POSITION, offset_y, offset_x);

        uint32_t x = popup->x + *offset_y;
        uint32_t y = *offset_x + popup->y;

        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }

    /* the button the pointer rests on takes the confirm key, yes otherwise */
    if (self->no.hover_time == 0) {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
            CALL(DialogButton_Press, &self->yes);
        }
    }
    if (self->no.hover_time != 0) {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
            CALL(DialogButton_Press, &self->no);
        }
    }

    if (self->yes.pressed != 0) {
        popup->done = 1;
        popup->answer = 1;
        CALL(Sound_PlayMenu, 1);
        return;
    }

    if (self->no.pressed != 0) {
        popup->answer = 0;
        popup->done = 1;
        CALL(Sound_PlayMenu, 1);
    }
}

/* forwards an argument to this object and, when a flag is clear, to two embedded subobjects */
GAME_FN(0x43fce0, THISCALL, uint32_t, YesNoDialog_Draw, (YesNoDialog *self, uint32_t arg)) {
    uint32_t result;

    CALL(Dialog_Draw, self, arg);

    if (self->dialog.popup.fade == 0) {
        VCALL(&self->yes, CONTROL_DRAW, arg);
        result = VCALL(&self->no, CONTROL_DRAW, arg);
    } else {
        result = self->dialog.popup.fade;
    }

    return result;
}
