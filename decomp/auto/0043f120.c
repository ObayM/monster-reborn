#include "../types/popup.h"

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
