#include "../types/dialogs.h"

/* Constructs the dialog, its icon list, the text style reference and the initial state. */
GAME_FN(0x442640, THISCALL, uint32_t, AttributeDialog_Construct, (AttributeDialog *self, uint32_t text_id, uint32_t wanted, uint32_t allowed)) {
    String file_name;
    String prefix;
    uint32_t path[4];
    uint32_t scratch[4];
    uint8_t alloc;

    CALL(Popup_Construct, self);

    self->dialog.text.alloc = (uint8_t)text_id;
    CALL(String_Tidy, &self->dialog.text, 0);

    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, &self->dialog.pictures);

    self->dialog.popup.vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0);

    /* from here the text_id slot is reused as a scratch pointer */
    Layout *icons = &self->icons;
    text_id = (uint32_t)(uintptr_t)icons;
    CALL(AssetList_Construct, icons);
    icons->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &icons->list.images);
    icons->list.vtbl = ADDR(ImageList_Vtable);
    icons->list.has_load_options = 0;
    icons->list.load_option_c = 0;
    icons->list.load_option_b = 0;
    icons->list.load_option_a = 0;

    icons->name.alloc = (uint8_t)text_id;
    CALL(String_Tidy, &icons->name, 0);
    icons->list.vtbl = ADDR(Layout_Vtable);

    text_id = (uint32_t)(uintptr_t)((uint8_t *)self + 0x174);
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = ADDR(SharedRef_TextLayoutVtable);
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x174) = ADDR(TextLayoutRef_Vtable);

    uint32_t factory = TextLayout_Factory;
    uint32_t default_layout = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, factory, 0), 4), factory, scratch);
    CALL(SharedRef_Assign, (uint8_t *)self + 0x178, default_layout);

    scratch[0] = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, scratch);
    scratch[0] = ADDR(BaseRef_Vtable);

    uint32_t fit_height = self->dialog.popup.height + 0x40;
    uint32_t fit_width = self->dialog.popup.width;
    self->dialog.popup.vtbl = ADDR(AttributeDialog_Vtable);
    CALL(Dialog_FitSize, self, fit_width, fit_height);

    uint32_t file = CALL(String_Construct, &file_name, STR(0x5eb8b4, "duel/card/icon.txt"), (uint8_t *)&text_id);
    uint32_t prefix_ref = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path, prefix_ref, file);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, icons, 0), 0), icons, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, &prefix, 1);
    CALL(String_Tidy, &file_name, 1);

    self->current = 0xffffffff;
    self->shown = 0xffffffff;
    self->chosen_time = 0;
    self->wanted = wanted;
    self->picked = 0;
    self->allowed = allowed;

    return (uint32_t)self;
}
