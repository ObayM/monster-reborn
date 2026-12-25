#include "../types/asset_list.h"
#include "../types/dialogs.h"
#include "../pictures.h"

/* builds the type-declaring popup, with an icon layout and a shared text layout for the type names */
GAME_FN(0x441c90, THISCALL, TypeDialog *, TypeDialog_Construct, (TypeDialog *self, uint32_t arg)) {
    CALL(Popup_Construct, self);

    self->dialog.text.alloc = (uint8_t)arg;
    CALL(String_Tidy, &self->dialog.text, 0);

    /* the style holder sits at 0x48, between the text and the picture layout (the header's
     * text_style field lands at 0x45, so it cannot be used for this) */
    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, &self->dialog.pictures);

    self->dialog.popup.vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, arg, 0);

    Layout *icons = &self->icons;
    CALL(AssetList_Construct, icons);
    icons->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &icons->list.images);
    icons->list.vtbl = ADDR(ImageList_Vtable);
    icons->list.has_load_options = 0;
    icons->list.load_option_c = 0;
    icons->list.load_option_b = 0;
    icons->list.load_option_a = 0;

    icons->name.alloc = (uint8_t)(uint32_t)icons;
    CALL(String_Tidy, &icons->name, 0);
    icons->list.vtbl = ADDR(Layout_Vtable);

    /* the name_style holder wraps a SharedRef to a text layout for the type names */
    struct NameStyleHolder {
        uint32_t vtbl;          /* 0x00 */
        SharedRef ref;          /* 0x04 */
    } *holder = (struct NameStyleHolder *)self->name_style;
    holder->ref.next = NULL;
    holder->ref.vtbl = ADDR(SharedRef_TextLayoutVtable);
    holder->ref.obj = NULL;
    holder->ref.prev = NULL;
    holder->vtbl = ADDR(TextLayoutRef_Vtable);

    void *factory = (void *)(uintptr_t)TextLayout_Factory;
    SharedRef new_layout_ref;
    uint32_t new_layout = VCALL(factory, 4, &new_layout_ref);
    CALL(SharedRef_Assign, &holder->ref, (void *)new_layout);

    new_layout_ref.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &new_layout_ref);
    new_layout_ref.vtbl = ADDR(BaseRef_Vtable);

    int32_t old_width = self->dialog.popup.width;
    int32_t height_with_icons = self->dialog.popup.height + 0x60;
    self->dialog.popup.vtbl = ADDR(TypeDialog_Vtable);
    CALL(Dialog_FitSize, self, old_width, height_with_icons);

    /* String_Construct wants the address of a byte to stand in for its empty allocator */
    uint32_t name_style_addr = (uint32_t)self->name_style;
    String path_string;
    uint8_t *path = (uint8_t *)CALL(String_Construct, &path_string,
                                    (const char *)STR(0x5eb8b4, "duel/card/icon.txt"), (uint8_t *)&name_style_addr);
    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);
    String prefix_string;
    uint8_t *prefix = (uint8_t *)CALL(String_Construct, &prefix_string,
                                      (const char *)STR(0x5eb5e0, "Mege/y/"), &empty_alloc);
    String full_string;
    CALL(String_Concat, &full_string, prefix, path);

    uint32_t *full_words = (uint32_t *)&full_string;
    CALL_THIS(VIRTUAL(icons, ASSETLIST_LOAD_FROM_FILE), icons,
              full_words[0], full_words[1], full_words[2], full_words[3]);

    CALL(String_Tidy, &prefix_string, 1);
    CALL(String_Tidy, &path_string, 1);

    self->selected = -1;
    self->shown = -1;
    self->chosen_time = 0;

    return self;
}
