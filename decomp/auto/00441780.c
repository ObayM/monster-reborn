#include "../types/asset_list.h"
#include "../types/card_info.h"
#include "../types/dialogs.h"

/* the stack frame slots the constructor uses */
typedef struct {
    uint32_t unused_00[4];
    RitualDialog *dialog;       /* 0x10 */
    uint32_t *path_slot;        /* 0x14 */
    String folder;              /* 0x18 */
    String file;                /* 0x28 */
    uint32_t unused_38[4];
    Layout *icons;              /* 0x48  also the file name's allocator */
    uint32_t folder_alloc;      /* 0x4c */
} Scratch;

static void release_text(char *text) {
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
}

/* builds the ritual dialog: its base classes, the text and icons, and it loads its layout file */
GAME_FN(0x441780, THISCALL, uint32_t, RitualDialog_Construct,
        (RitualDialog *self, uint32_t text_id, uint32_t level_count)) {
    Scratch *scratch = (Scratch *)guest_frame();
    scratch->dialog = self;
    uint32_t unset[4]; /* nothing writes this */
    uint32_t path[4];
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
    CALL(Dialog_LoadText, self, text_id, 0);

    Layout *icons = &self->icons;
    scratch->icons = icons;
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

    popup->vtbl = ADDR(RitualDialog_Vtable);
    self->level_count = level_count;

    uint32_t file = CALL(String_Construct, &scratch->file, STR(0x5eba84, "duel/dialog/ritualdlg.txt"), &scratch->icons);
    uint32_t folder = CALL(String_Construct, &scratch->folder, STR(0x5eb5e0, "Mege/y/"), &scratch->folder_alloc);

    /* the path is passed on the stack by value */
    path[0] = unset[0];
    path[1] = unset[1];
    path[2] = unset[2];
    path[3] = unset[3];
    scratch->path_slot = unset;
    CALL(String_Concat, path, folder, file);

    VCALL(icons, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, &scratch->folder, 1);
    release_text(scratch->file.text);

    CALL(Dialog_FitSize, self, popup->width, popup->height + 40);
    popup->y += -(popup->height / 2);

    return (uint32_t)self;
}
