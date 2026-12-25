/* Declare attributes */
#include "../types/asset_list.h"
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/text_layout.h"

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

GAME_DELETE(0x442840, AttributeDialog_Delete, AttributeDialog_Destruct)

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

/* lets go of the attribute dialog's name style and icons, then the dialog's pictures, text style, text and popup base */
GAME_FN(0x442860, THISCALL, uint32_t, AttributeDialog_Destruct, (AttributeDialog *self)) {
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

/* works out where one of the attribute icons sits, from the window's position */
GAME_FN(0x442a10, THISCALL, uint32_t *, AttributeDialog_GetSlotPos, (AttributeDialog *self, uint32_t *out, uint32_t index)) {
    uint32_t x = (index - 3) << 5;
    x += self->dialog.popup.x;
    uint32_t y = self->dialog.popup.y - 0x10;
    out[0] = x;
    out[1] = y;
    return out;
}

/* moves the real mouse pointer onto one of the icons */
GAME_FN(0x442a40, THISCALL, uint32_t, AttributeDialog_ShowPointer, (AttributeDialog *self)) {
    uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0);
    uint32_t *pos = (uint32_t *)CALL(AttributeDialog_GetSlotPos, self, out, 0);
    return CALL(PointerGlide_Start, Pointer_Object, pos[0] + 0x10, pos[1] + 0x10);
}

/* finds the attribute icon under the pointer and picks it when confirmed, until enough are picked */
GAME_FN(0x442a70, THISCALL, void, AttributeDialog_HandleInput, (AttributeDialog *dialog, uint32_t mouse)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *self = (uint8_t *)dialog;
    int32_t i;

    VCALL(mouse, 0x04, frame + 0x18, frame + 0x1c);

    dialog->shown = dialog->current;
    dialog->current = -1;
    if (!(uint8_t)VCALL(dialog, POPUP_HIT_TEST)) {
        return;
    }

    uint32_t shared = FIELD(uint32_t, self, 0x138);
    FIELD(uint32_t, frame, 0x0c) = 0;
    VCALL(shared, 0x00, frame + 0x0c);

    VCALL(self + 0xe8, 0x08, FIELD(uint32_t, frame, 0x0c), 0xffffffff);
    FIELD(uint32_t *, self, 0x110)[FIELD(uint32_t, frame, 0x0c)] = 0;
    uint32_t picture = FIELD(uint32_t, FIELD(uint32_t, self, 0x148), FIELD(uint32_t, frame, 0x0c) * 8 + 4);
    VCALL(picture, SURFACE_GET_SIZE, frame + 0x14, frame + 0x20);
    /* the picture is a strip of icons, as many as the layout says */
    FIELD(int32_t, frame, 0x14) /= FIELD(int32_t, dialog->icons.list.names, 4);

    for (i = 0; i < 6; i++) {
        uint32_t spot = CALL(AttributeDialog_GetSlotPos, dialog, frame + 0x0c, i);
        int32_t x = FIELD(int32_t, frame, 0x18);
        int32_t left = FIELD(int32_t, spot, 0);
        int32_t top = FIELD(int32_t, spot, 4);
        if (x < left || x >= (int32_t)(left + FIELD(uint32_t, frame, 0x14) * 2)) {
            continue;
        }
        int32_t y = FIELD(int32_t, frame, 0x1c);
        if (y < top || y >= (int32_t)(top + FIELD(uint32_t, frame, 0x20) * 2)) {
            continue;
        }

        uint32_t allowed = dialog->allowed;
        dialog->current = i;
        if (allowed & (1u << (i & 31))) {
            uint32_t confirmed = VCALL(mouse, 0x2c);
            if (!(uint8_t)confirmed) {
                confirmed = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
            }
            if ((uint8_t)confirmed) {
                goto chosen;
            }
        }
    }
    return;

chosen:;
    uint32_t allowed = dialog->allowed;
    uint32_t bit = 1u << (i & 31);
    uint32_t picked = dialog->picked;
    uint32_t answer = dialog->dialog.popup.answer;

    dialog->chosen_time = 0;
    answer |= bit;
    picked++;
    dialog->allowed = allowed ^ bit;
    uint32_t wanted = dialog->wanted;
    dialog->dialog.popup.answer = answer;
    dialog->picked = picked;
    if (picked == wanted) {
        dialog->dialog.popup.done = 1;
        dialog->dialog.popup.answer = answer;
    }

    VCALL(mouse, 0x18);
    CALL(Sound_PlayMenu, 1);
}

/* moves the attribute selection with the arrow keys and redraws the name of the chosen attribute */
GAME_FN(0x442c00, THISCALL, void, AttributeDialog_Update, (AttributeDialog *self)) {
    CALL(Dialog_Update, self);

    if (self->picked != 0) {
        self->chosen_time += 1;
    }

    if (self->dialog.popup.done) {
        return;
    }

    if (self->dialog.popup.fade == 0) {
        int moved;

        moved = (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0;
        if (!moved) {
            moved = (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0;
        }

        if (moved) {
            uint32_t slot_pos[2];
            uint32_t new_current;
            uint32_t *slot;
            uint32_t x;
            uint32_t y;

            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
                if (self->current < 1) {
                    new_current = 5;
                } else {
                    new_current = (uint32_t)self->current - 1u;
                }
            } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0) {
                if (self->current < 5) {
                    new_current = (uint32_t)self->current + 1u;
                } else {
                    new_current = 0;
                }
            } else {
                new_current = slot_pos[0];   /* both keys came up again between the checks */
            }

            slot = (uint32_t *)CALL(AttributeDialog_GetSlotPos, self, slot_pos, new_current);
            x = *slot + 0x10u;
            y = slot[1] + 0x10u;

            CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
            CALL(Sound_PlayMenu, 0);
        }
    }

    if (self->current >= 0 && self->current != self->shown) {
        volatile uint32_t style[4];   /* a list node: vtable, object, next, prev */
        TextStyle *text_style;
        uint32_t text_id;
        uint32_t attribute_text;
        uint8_t *name_style;
        uint32_t vtbl;
        uint32_t arg;
        uint32_t obj;
        uint32_t next;
        uint32_t prev;

        CALL(TextLayout_CreateStyle, (uint32_t)(uintptr_t)style);

        text_style = (TextStyle *)style[1];
        text_id = (uint32_t)self->current + 1u;
        attribute_text = CALL(Card_AttributeText, text_id);
        CALL(TextStyle_SetText, text_style, attribute_text);

        text_style = (TextStyle *)style[1];
        text_style->font = CALL(Language_AdjustId, 1);

        text_style = (TextStyle *)style[1];
        text_style->bold = 1;

        text_style = (TextStyle *)style[1];
        CALL(TextStyle_SetSize, text_style, 0x12);

        text_style = (TextStyle *)style[1];
        text_style->color = 0x80ff80;

        text_style = (TextStyle *)style[1];
        text_style->width = self->dialog.popup.width;

        name_style = self->name_style;

        vtbl = *(uint32_t *)name_style;
        arg = style[1];
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[1], name_style, arg);

        vtbl = *(uint32_t *)name_style;
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[3], name_style);

        vtbl = *(uint32_t *)name_style;
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[4], name_style, 0xffffffff);

        style[0] = ADDR(TextLayoutRef_BaseVtable) + 0x28;
        next = style[2];

        if (next != 0) {
            if (next == (uint32_t)(uintptr_t)&style[0]) {
                obj = style[1];
                if (obj != 0) {
                    vtbl = *(uint32_t *)(uintptr_t)obj;
                    CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[0], obj, 1);
                }
            } else {
                prev = style[3];
                *(uint32_t *)(next + 0x0c) = prev;

                prev = style[3];
                next = style[2];
                *(uint32_t *)(prev + 0x08) = next;
            }
        }
    }
}

/* the stack frame slots the function uses */
typedef struct {
    uint32_t unused_00[4];
    int32_t width;              /* 0x10  of the strip, then of one icon */
    uint32_t index;             /* 0x14 */
    uint32_t alpha;             /* 0x18 */
    int32_t height;             /* 0x1c */
    uint32_t x;                 /* 0x20 */
    uint32_t y;                 /* 0x24 */
    uint32_t size[2];           /* 0x28 */
    uint32_t pos[2];            /* 0x30 */
    uint32_t part[4];           /* 0x38 */
    uint32_t unused_48;
    uint32_t target;            /* 0x4c  where the original's argument lies */
} Scratch;

static void use_icon(AttributeDialog *self, Layout *icons, Scratch *scratch) {
    void *numbers = self->icons.list.ref.obj;
    scratch->index = 0;
    VCALL(numbers, 0, &scratch->index);
    VCALL(icons, ASSETLIST_USE, scratch->index, 0xffffffffu);
    FIELD(uint32_t *, self, 0x110)[scratch->index] = 0;
}

/* Draws the six attribute icons, dimmed when unavailable, then the name of the current one. */
GAME_FN(0x442df0, THISCALL, uint32_t, AttributeDialog_Draw, (AttributeDialog *self, uint32_t target)) {
    Scratch *scratch = (Scratch *)guest_frame();

    CALL(Dialog_Draw, self, target);
    if (self->dialog.popup.fade != 0)
        return self->dialog.popup.fade;

    Layout *icons = &self->icons;
    use_icon(self, icons, scratch);
    uint32_t image = (uint32_t)((OwnedPtr *)self->icons.list.images.first)[scratch->index].ptr;
    PICTURE_SIZE(image, &scratch->width, &scratch->height);
    scratch->width = scratch->width / FIELD(int32_t, self->icons.list.names, 4);

    for (uint32_t i = 0; i < 6; i++) {
        uint32_t *pos = (uint32_t *)CALL(AttributeDialog_GetSlotPos, self, scratch->pos, i);
        uint32_t x = pos[0];
        uint32_t y = pos[1];
        scratch->x = x;
        scratch->y = y;
        uint32_t width = scratch->width;
        scratch->part[0] = i * width;
        scratch->part[3] = scratch->height;
        scratch->size[0] = width + width;
        uint32_t height = scratch->height;
        scratch->size[1] = height + height;
        scratch->part[1] = 0;
        scratch->part[2] = (i + 1) * width;
        scratch->alpha = 0x100;

        uint32_t bit = 1u << i;
        if (!(self->dialog.popup.answer & bit) || (self->chosen_time & 2)) {
            if (!(self->allowed & bit))
                scratch->alpha = 0x20;
            else if (i != (uint32_t)self->current)
                scratch->alpha = 0x80;
        }

        use_icon(self, icons, scratch);
        image = (uint32_t)((OwnedPtr *)self->icons.list.images.first)[scratch->index].ptr;
        DRAW_FADED(scratch->target, image, scratch->x, scratch->y, scratch->alpha, scratch->part, scratch->size);
    }

    int32_t current = self->current;
    if (current < 0)
        return current;

    void *name_style = self->name_style;
    image = VCALL(name_style, 8);
    PICTURE_SIZE(image, &scratch->width, &scratch->height);

    int32_t y = self->dialog.popup.y + 24;
    int32_t x = self->dialog.popup.x - scratch->width / 2;
    uint32_t screen = scratch->target;
    uint32_t screen_vtbl = FIELD(uint32_t, screen, 0);
    uint32_t text = VCALL(name_style, 8);
    return CALL_THIS(FIELD(uint32_t, screen_vtbl, 0x4c), screen, text, x, y, 0, 0, 0);
}
