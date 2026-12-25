/* Declare a monster type */
#include "../types/asset_list.h"
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/text_layout.h"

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

GAME_DELETE(0x441e80, TypeDialog_Delete, TypeDialog_Destruct)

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

static void leave_ring(SharedRef *ref) {
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj)
                VCALL(ref->obj, 0, 1);
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
}

/* lets go of the type dialog's name style and icons, then the dialog's pictures, text style, text and popup base */
GAME_FN(0x441ea0, THISCALL, uint32_t, TypeDialog_Destruct, (TypeDialog *self)) {
    TextLayoutRef *name = &FIELD(TextLayoutRef, self, 0x174);
    SharedRef *name_layout = &name->layout;
    name_layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    leave_ring(name_layout);
    name_layout->vtbl = ADDR(BaseRef_Vtable);
    name->vtbl = ADDR(TextLayoutRef_BaseVtable);

    Layout *icons = &self->icons;
    release_string(&icons->name);
    icons->list.vtbl = ADDR(ImageList_Vtable);
    VCALL(&icons->list, 0x14, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &icons->list.images);
    CALL(OwnVec_Clear, &icons->list.images);
    CALL(AssetList_Destruct, icons);

    Dialog *dialog = &self->dialog;
    CALL(String_Tidy, &dialog->pictures.name, 1);
    dialog->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL(ImageList_FreeAll, &dialog->pictures.list);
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

/* computes a 10-column grid cell's pixel position into an output pair */
GAME_FN(0x442050, THISCALL, uint32_t, TypeDialog_GetCellPos, (Popup *self, uint32_t *out, int32_t index)) {
    int32_t column = index % 10;
    int32_t row = index / 10;

    out[0] = ((uint32_t)(column - 5) << 5) + self->x;
    out[1] = ((uint32_t)row << 5) + self->y - 0x20u;
    return (uint32_t)out;
}

/* glides the mouse pointer to the middle of the cell the dialog is pointing at */
GAME_FN(0x4420a0, THISCALL, uint32_t, TypeDialog_ShowPointer, (TypeDialog *self)) {
    uint32_t *out = (uint32_t *)guest_frame();
    uint32_t *pos = (uint32_t *)CALL(TypeDialog_GetCellPos, self, (uint32_t)out, 0);
    uint32_t x = pos[0] + 0x10;
    uint32_t y = pos[1] + 0x10;
    return CALL(PointerGlide_Start, Pointer_Object, x, y);
}

/* highlights the type cell under the pointer and answers with it once the cell is clicked or KEY_CONFIRM is pressed */
GAME_FN(0x4420d0, THISCALL, uint32_t, TypeDialog_HandleInput, (TypeDialog *self, void *input))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t result;
    uint8_t *object;

    VCALL(input, 4, frame + 0x14, frame + 0x18);

    self->shown = self->selected;
    self->selected = -1;

    result = VCALL(self, POPUP_HIT_TEST);
    if (!(uint8_t)result)
        return result;

    /* the shared object the type icons are held through, inside self->icons */
    object = FIELD(uint8_t *, self, 0x138);
    FIELD(volatile uint32_t, frame, 0x2c) = 1;
    VCALL(object, 0, frame + 0x2c);

    {
        uint32_t index = FIELD(volatile uint32_t, frame, 0x2c);
        VCALL((uint8_t *)self + 0xe8, ASSETLIST_USE, index, 0xffffffffu);

        index = FIELD(volatile uint32_t, frame, 0x2c);
        FIELD(volatile uint32_t *, self, 0x110)[index] = 0;

        index = FIELD(volatile uint32_t, frame, 0x2c);
        object = ((OwnedPtr *)self->icons.list.images.first)[index].ptr;
        PICTURE_SIZE((uint32_t)object, frame + 0x10, frame + 0x1c);
    }

    /* the strip is names[1].offset cells wide */
    int32_t width = FIELD(volatile int32_t, frame, 0x10);
    int32_t columns = FIELD(volatile int32_t, FIELD(uint8_t *, self, 0xf0), 0xc);
    FIELD(volatile int32_t, frame, 0x10) = width / columns;

    result = 0;
    for (int32_t type = 0; type < 20; type++) {
        volatile int32_t *cell = (volatile int32_t *)CALL(TypeDialog_GetCellPos, self, frame + 0x20, type);
        int32_t x = cell[0];
        int32_t y = cell[1];

        int32_t pointer_x = FIELD(volatile int32_t, frame, 0x14);
        if (pointer_x < x) {
            result = x;
            continue;
        }
        uint32_t right = x + FIELD(volatile int32_t, frame, 0x10) * 2;
        if (pointer_x >= (int32_t)right) {
            result = right;
            continue;
        }
        int32_t pointer_y = FIELD(volatile int32_t, frame, 0x18);
        if (pointer_y < y) {
            result = pointer_y;
            continue;
        }
        if (pointer_y >= y + FIELD(volatile int32_t, frame, 0x1c) * 2) {
            result = pointer_y;
            continue;
        }

        self->selected = type;

        if (!(uint8_t)VCALL(input, MOUSE_IS_PRESSED2)) {
            result = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
            if (!(uint8_t)result)
                continue;
        }

        self->dialog.popup.done = 1;
        self->dialog.popup.answer = type;
        VCALL(input, 0x18);
        return CALL(Sound_PlayMenu, 1);
    }
    return result;
}

/* the dialog stays busy until its chosen_time counter reaches 16 */
GAME_FN(0x442210, THISCALL, uint32_t, TypeDialog_IsIdle, (TypeDialog *self)) {
    return (uint32_t)(self->chosen_time >= 0x10);
}

/* the style object behind a shared reference; read again after every call that may have replaced it */
static inline TextStyle *Shared_Style(SharedRef *ref) {
    return (TextStyle *)(uintptr_t)*(volatile uint32_t *)&ref->obj;
}

/* Moves the highlighted monster type with the left and right keys, and shows the name of the type it is on */
GAME_FN(0x442220, THISCALL, void, TypeDialog_Update, (TypeDialog *self)) {
    uint32_t dialog = (uint32_t)(uintptr_t)self;

    CALL(Dialog_Update, dialog);

    if (self->dialog.popup.done) {
        self->chosen_time = self->chosen_time + 1;
        return;
    }

    if (self->dialog.popup.fade == 0) {
        int pressed = 0;
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) {
            pressed = 1;
        } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) {
            pressed = 1;
        }
        if (pressed) {
            uint32_t index, cell[2];
            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) {
                int32_t selected = self->selected;
                if (selected < 1) index = 0x13;
                else index = selected - 1;
            } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) {
                int32_t selected = self->selected;
                if (selected < 0x13) index = selected + 1;
                else index = 0;
            } else {
                index = cell[0];   /* one of the two keys was down a moment ago, so this is not reached */
            }
            uint32_t *pos = (uint32_t *)(uintptr_t)CALL(TypeDialog_GetCellPos, dialog, cell, index);
            uint32_t x = *pos + 0x10;
            uint32_t y = pos[1] + 0x10;
            CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
            CALL(Sound_PlayMenu, 0);
        }
    }

    int32_t selected = self->selected;
    if (selected >= 0 && selected != self->shown) {
        SharedRef ref;
        CALL(TextLayout_CreateStyle, &ref);

        uint32_t type_index = self->selected + 1;
        TextStyle *style = Shared_Style(&ref);
        uint32_t type_text = CALL(Card_TypeText, type_index);
        CALL(TextStyle_SetText, style, type_text);

        style = Shared_Style(&ref);
        style->font = CALL(Language_AdjustId, 1);

        style = Shared_Style(&ref);
        style->bold = 1;

        style = Shared_Style(&ref);
        CALL(TextStyle_SetSize, style, 0x12);

        style = Shared_Style(&ref);
        style->color = 0x80ff80;

        style = Shared_Style(&ref);
        style->width = self->dialog.popup.width;

        uint8_t *name_style = self->name_style;
        style = Shared_Style(&ref);
        VCALL(name_style, TEXTLAYOUT_SET_STYLE, style);
        VCALL(name_style, TEXTLAYOUT_ARRANGE_ROWS);
        VCALL(name_style, TEXTLAYOUT_ADD_TEXT, -1);

        /* let go of the style; when this was the last share, the object deletes itself and we are done */
        ref.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
        SharedRef *next = ref.next;
        if (next != NULL) {
            if (next == &ref) {
                void *obj = ref.obj;
                if (obj != NULL) {
                    VCALL(obj, 0, 1);
                    return;
                }
            } else {
                SharedRef *prev = ref.prev;
                next->prev = prev;
                prev->next = next;
            }
        }
    }
}

static uint32_t Rd32(uint32_t addr) { return *(uint32_t *)addr; }

static void Wr32(uint32_t addr, uint32_t val) { *(uint32_t *)addr = val; }

static uint8_t Rd8(uint32_t addr) { return *(uint8_t *)addr; }

static uint32_t Vfn(uint32_t obj, uint32_t off) {
    return Rd32(Rd32(obj) + off);
}

/* Draws the 20 type cells over the dialog, then the name of the selected type. */
GAME_FN(0x442420, THISCALL, uint32_t, TypeDialog_Draw, (uint32_t self, uint32_t child)) {
    uint32_t gf = (uint32_t)guest_frame();

    CALL(Dialog_Draw, self, child);

    uint32_t cond = Rd32(self + 0x14);
    if (cond != 0) {
        return cond;
    }

    uint32_t esi = self + 0xe8;

    uint32_t obj138 = Rd32(self + 0x138);
    Wr32(gf + 0x10, 1);
    CALL_THIS(Vfn(obj138, 0), obj138, gf + 0x10);

    uint32_t idx = Rd32(gf + 0x10);
    CALL_THIS(Vfn(esi, 8), esi, idx, 0xffffffffu);

    uint32_t clear_base = Rd32(esi + 0x28);
    uint32_t idx2 = Rd32(gf + 0x10);
    Wr32(clear_base + idx2 * 4, 0);

    uint32_t arr = Rd32(esi + 0x60);
    uint32_t idx3 = Rd32(gf + 0x10);
    uint32_t obj = Rd32(arr + idx3 * 8 + 4);
    CALL_THIS(Vfn(obj, 0x38), obj, gf + 0x48, gf + 0x14);

    int32_t num = (int32_t)Rd32(gf + 0x48);
    uint32_t divobj = Rd32(self + 0xf0);
    int32_t den = (int32_t)Rd32(divobj + 0xc);
    int32_t quotient = num / den;
    Wr32(gf + 0x48, (uint32_t)quotient);

    int32_t i = 0;
    for (;;) {
        uint32_t gridret = CALL(TypeDialog_GetCellPos, self, gf + 0x2c, (uint32_t)i);

        uint32_t p0 = Rd32(gridret);
        Wr32(gf + 0x1c, p0);

        uint32_t p1 = Rd32(gridret + 4);
        uint32_t qval = Rd32(gf + 0x48);

        uint32_t iq = (uint32_t)i * qval;
        Wr32(gf + 0x34, iq);

        uint32_t next_i = (uint32_t)i + 1;
        Wr32(gf + 0x18, next_i);

        uint32_t next_iq = next_i * qval;
        Wr32(gf + 0x3c, next_iq);

        uint32_t base = Rd32(gf + 0x14);
        Wr32(gf + 0x20, p1);

        uint32_t twoq = qval + qval;
        uint32_t twobase = base + base;
        Wr32(gf + 0x38, 0);
        Wr32(gf + 0x28, twobase);

        uint32_t selected = Rd32(self + 0x188);
        int is_selected = ((uint32_t)i == selected);
        Wr32(gf + 0x40, base);
        Wr32(gf + 0x24, twoq);

        int branch_a = 0;
        if (is_selected) {
            if ((Rd8(self + 0x190) & 2) == 0) {
                branch_a = 1;
            }
        }

        uint32_t obj138b = Rd32(esi + 0x50);
        Wr32(gf + 0x10, 1);
        CALL_THIS(Vfn(obj138b, 0), obj138b, gf + 0x10);

        uint32_t idxb = Rd32(gf + 0x10);
        CALL_THIS(Vfn(esi, 8), esi, idxb, 0xffffffffu);

        uint32_t clear_b = Rd32(esi + 0x28);
        uint32_t idxc = Rd32(gf + 0x10);
        Wr32(clear_b + idxc * 4, 0);

        uint32_t v20 = Rd32(gf + 0x20);
        uint32_t v1c = Rd32(gf + 0x1c);
        uint32_t p2vt = Rd32(child);
        uint32_t arr_b = Rd32(esi + 0x60);
        uint32_t idxd = Rd32(gf + 0x10);
        uint32_t obj_b = Rd32(arr_b + idxd * 8 + 4);

        if (branch_a) {
            CALL_THIS(Rd32(p2vt + 0x4c), child, obj_b, v1c, v20,
                      gf + 0x34, gf + 0x24, 0);
        } else {
            CALL_THIS(Rd32(p2vt + 0x48), child, obj_b, v1c, v20,
                      0x80, gf + 0x34, gf + 0x24, 0);
        }

        i = (int32_t)Rd32(gf + 0x18);
        if (!(i < 0x14)) {
            break;
        }
    }

    uint32_t selected_final = Rd32(self + 0x188);
    if ((int32_t)selected_final < 0) {
        return selected_final;
    }

    uint32_t obj174 = self + 0x174;
    uint32_t retobj = CALL_THIS(Vfn(obj174, 8), obj174);
    CALL_THIS(Vfn(retobj, 0x38), retobj, gf + 0x48, gf + 0x14);

    uint32_t ybase = Rd32(self + 0x20) + 0x28;
    uint32_t v48 = Rd32(gf + 0x48);
    uint32_t xbase = Rd32(self + 0x1c);
    uint32_t p2vt_final = Rd32(child);

    int32_t half = (int32_t)v48 / 2;
    uint32_t x = xbase - (uint32_t)half;

    uint32_t ret2 = CALL_THIS(Vfn(obj174, 8), obj174);
    uint32_t ret3 = CALL_THIS(Rd32(p2vt_final + 0x4c), child, ret2, x, ybase, 0, 0, 0);
    return ret3;
}
