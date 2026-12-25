/* Message with one button */
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/keys.h"

GAME_EMPTY_INIT(0x43f0f0, OkDialog_StaticInit)

/* constructs the dialog: sets up the popup, loads its pictures and text, and adds the OK button */
GAME_FN(0x43f120, THISCALL, uint32_t *, OkDialog_Construct,
        (Dialog *self, uint32_t arg))
{
    uint8_t allocByte = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);

    self->popup.vtbl = ADDR(Popup_Vtable);
    self->popup.answer = 0;
    self->popup.dragging = 0;
    self->popup.done = 0;
    self->popup.layer = 0x700;
    self->popup.fade = 0x100;

    self->text.alloc = (uint8_t)arg;
    String_Reset(&self->text);

    SharedRef *text_ref = &FIELD(SharedRef, self, 0x4c);
    text_ref->obj = NULL;
    text_ref->vtbl = ADDR(SharedRef_TextLayoutVtable);
    text_ref->prev = NULL;
    text_ref->next = NULL;
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_Vtable);

    uint32_t factory = TextLayout_Factory;
    uint32_t factory_vtbl = *(uint32_t *)factory;
    SharedRef created;
    uint32_t created_ptr = CALL_THIS(*(uint32_t *)(factory_vtbl + 4), factory, &created);

    CALL(SharedRef_Assign, text_ref, created_ptr);
    created.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &created);
    created.vtbl = ADDR(BaseRef_Vtable);

    CALL(ImageList_ConstructBase, &self->pictures);
    CALL(Vector_Construct, &self->pictures.list.images);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;

    CALL(Vector_ConstructWithAlloc, &self->pictures.name, &allocByte);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    self->popup.vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, arg, 1);

    DialogButton *button = &FIELD(DialogButton, self, 0xe8);
    CALL(DialogButton_Construct, button, 0, 0);

    int32_t x = self->popup.x;
    int32_t y = self->popup.y;
    self->popup.vtbl = ADDR(OkDialog_Vtable);
    VCALL(button, CONTROL_SET_ORIGIN, x, y);

    uint32_t half = (uint32_t)(self->popup.height / 2);
    VCALL(button, CONTROL_SET_POSITION, 0, half);

    return (uint32_t *)self;
}

/* A second copy of the Dialog destructor. */
GAME_FN(0x43f2a0, THISCALL, uint32_t, Dialog_DestructCopy, (uint8_t *self)) {
    CALL(String_Tidy, self + 0xd8, 1);
    *(uint32_t *)(self + 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x5c, 0x7fffffff);
    uint32_t last = *(uint32_t *)(self + 0xc0);
    uint32_t first = *(uint32_t *)(self + 0xbc);
    CALL(OwnVec_Erase, self + 0xb8, first, last);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(AssetList_Destruct, self + 0x5c);
    *(uint32_t *)(self + 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    *(uint32_t *)(self + 0x4c) = ADDR(BaseRef_Vtable);
    *(uint32_t *)(self + 0x48) = ADDR(TextLayoutRef_BaseVtable);
    char *text = *(char **)(self + 0x38);
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t ref = *users;
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(ref - 1);
        }
    }
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;
    *(uint32_t *)(self + 0x40) = 0;
    *(uint32_t *)(self + 0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

GAME_DELETE(0x43f3b0, Dialog_Delete, Dialog_Destruct)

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

/* forwards the call to the ok button sub-object */
GAME_FN(0x43f4d0, THISCALL, uint32_t, OkDialog_HandleInput, (OkDialog *self, uint32_t arg)) {
    return VCALL(&self->ok, CONTROL_UPDATE);
}

GAME_FN(0x43f4f0, THISCALL, uint32_t, OkDialog_IsIdle, (OkDialog *self)) {
    return self->ok.press_time == 0;
}

GAME_DELETE(0x43f500, OkDialog_Delete, OkDialog_Destruct)

/* destructor: tears down the ok button, the pictures and the text, then the popup base */
GAME_FN(0x43f520, THISCALL, uint32_t, OkDialog_Destruct, (uint8_t *self)) {
    uint32_t text;
    uint8_t *users;
    uint8_t uses;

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
    text = FIELD(uint32_t, self, 0x38);
    if (text != 0) {
        users = (uint8_t *)(text - 1);
        uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* Updates the OK dialog: positions its button, moves the pointer there on arrow keys, and finishes when pressed */
GAME_FN(0x43f630, THISCALL, void, OkDialog_Update, (OkDialog *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *p0 = (uint32_t *)(frame + 4);
    uint32_t *p1 = (uint32_t *)(frame + 8);

    CALL(Dialog_Update, self);
    if (self->dialog.popup.done) return;
    if (self->dialog.popup.fade) return;

    VCALL(&self->ok.control, CONTROL_SET_ORIGIN, self->dialog.popup.x, self->dialog.popup.y);

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0) {
        VCALL(&self->ok.control, CONTROL_GET_POSITION, p0, p1);
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, self->dialog.popup.y,
                  self->dialog.popup.x + *p0, *p1 + self->dialog.popup.y);
        CALL(Sound_PlayMenu, 0);
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
        CALL(DialogButton_Press, &self->ok);
    }

    if (self->ok.pressed) {
        self->dialog.popup.done = 1;
        self->dialog.popup.answer = 1;
        CALL(Sound_PlayMenu, 1);
    }
}

/* draws the dialog, then the OK button once the window has finished opening */
GAME_FN(0x43f710, THISCALL, void, OkDialog_Draw, (OkDialog *self, uint32_t arg))
{
    CALL(Dialog_Draw, self, arg);
    if (self->dialog.popup.fade == 0)
        VCALL(&self->ok, CONTROL_DRAW, arg);
}
