/* Pick ritual tributes */
#include "../types/asset_list.h"
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../pictures.h"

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

GAME_DELETE(0x441940, RitualDialog_Delete, RitualDialog_Destruct)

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

/* lets go of the ritual dialog's icons, then the dialog's pictures, text style, text and popup base */
GAME_FN(0x441960, THISCALL, uint32_t, RitualDialog_Destruct, (RitualDialog *self)) {
    Layout *icons = &self->icons;
    release_string(&icons->name);
    icons->list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&icons->list, 0x14, 0x7fffffff);
    CALL(OwnVec_Erase, &icons->list.images, icons->list.images.first, icons->list.images.last);
    CALL(OwnVec_Clear, &icons->list.images);
    CALL(AssetList_Destruct, icons);

    Dialog *dialog = &self->dialog;
    CALL(String_Tidy, &dialog->pictures.name, 1);
    dialog->pictures.list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&dialog->pictures.list, 0x14, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &dialog->pictures.list.images);
    CALL(OwnVec_Clear, &dialog->pictures.list.images);
    CALL(AssetList_Destruct, &dialog->pictures.list);

    TextLayoutRef *style = &FIELD(TextLayoutRef, dialog, 0x48);
    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, &dialog->text, 1);
    dialog->popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* Closes the dialog once it has been answered, the table is idle and a tribute has been chosen. */
GAME_FN(0x441ad0, THISCALL, void, RitualDialog_Update, (RitualDialog *self)) {
    CALL(Dialog_Update, self);
    if (self->dialog.popup.done == 0 && self->dialog.popup.fade == 0 &&
        CALL(CardViews_IsBusy) == 0 && CALL_STD(AT_Ritual_ClickTribute) != 0) {
        CALL(Popup_Close, self, 0);
    }
}

typedef struct RitualFrame {
    uint8_t unused[0x10];
    uint32_t icon;
    int32_t offset;
    int32_t row_width;
    int32_t step;
    int32_t icon_width;
    int32_t icon_height;
    int32_t icon_y;
    int32_t row_height;
} RitualFrame;

/* draws a row of icons under the text, one per level of the ritual, the ones still missing with the other picture */
GAME_FN(0x441b10, THISCALL, void, RitualDialog_Draw, (void *self, uint32_t target))
{
    /* the icon number and the sizes come back through the guest frame */
    RitualFrame *f = (RitualFrame *)guest_frame();
    RitualDialog *dialog = (RitualDialog *)self;

    CALL(Dialog_Draw, self, target);
    if (dialog->dialog.popup.fade != 0) {
        return;
    }

    uint32_t shared = FIELD(uint32_t, self, 0x138);
    f->icon = 0;
    VCALL(shared, 0x00, &f->icon);
    VCALL((uint8_t *)self + 0xe8, 0x08, f->icon, 0xffffffff);
    FIELD(uint32_t *, self, 0x110)[f->icon] = 0;
    uint32_t picture = FIELD(uint32_t, FIELD(uint32_t, self, 0x148), f->icon * 8 + 4);
    VCALL(picture, SURFACE_GET_SIZE, &f->icon_width, &f->icon_height);

    uint32_t text = VCALL((uint8_t *)self + 0x48, 0x08);
    VCALL(text, SURFACE_GET_SIZE, &f->row_width, &f->row_height);

    /* the icons move closer together when they don't fit */
    int32_t row = f->row_width;
    int32_t width = f->icon_width;
    int32_t count = dialog->level_count;
    int32_t room = row - width;
    int32_t step = width + 2;
    f->step = step;
    if (room < count * step) {
        f->step = room / count;
    }
    if (count <= 0) {
        return;
    }

    f->offset = 0;
    int32_t i = 0;
    do {
        int32_t x = dialog->dialog.popup.x - f->row_width / 2 + f->offset;
        int32_t half_height = dialog->dialog.popup.height / 2;
        int32_t half_icon = f->icon_height / 2;
        f->icon_y = (uint32_t)half_height - (uint32_t)half_icon + FIELD(uint32_t, self, 0x20) - 25u;

        uint32_t levels_left = CALL(Ritual_LevelsLeft);
        uint32_t lit = i >= (int32_t)(dialog->level_count - levels_left);
        uint32_t source = FIELD(uint32_t, self, 0x138);
        f->icon = lit;
        VCALL(source, 0x00, &f->icon);
        VCALL((uint8_t *)self + 0xe8, 0x08, f->icon, 0xffffffff);
        FIELD(uint32_t *, self, 0x110)[f->icon] = 0;

        VCALL(target, 0x08, FIELD(uint32_t, FIELD(uint32_t, self, 0x148), f->icon * 8 + 4), x, f->icon_y, 0, 0, 0);
        int32_t next = f->offset + f->step;
        count = dialog->level_count;
        i++;
        f->offset = next;
    } while (i < count);
}
