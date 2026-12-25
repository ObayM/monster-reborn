/* Text dialog: layout, drawing, hit test */
#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/popup.h"
#include "../types/text_layout.h"

/* loads the dialog pictures, sets the text and sizes the window */
GAME_FN(0x487e70, THISCALL, void, Dialog_LoadText, (Dialog *self, uint32_t text, uint32_t tall)) {
    self->popup.x = GAME_VAR(int32_t, 0x5db570);
    self->popup.y = 300;

    Layout *pictures = &self->pictures;
    String file, directory, path;
    uint8_t file_allocator, directory_allocator;
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ec7bc, "duel/dialog/dialog.txt"), &file_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_allocator);
    CALL(String_Concat, &path, directory_string, file_string);
    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);
    CALL(String_Tidy, &directory, 1);
    CALL(String_Tidy, &file, 1);

    FIELD(uint32_t, self, 0x44) = tall;     /* unknown_44, written as 32 bits */
    /* a small number is a dialog text's index; the size is written over the arguments later */
    uint32_t body = text;
    if (!(body & 0xfffe0000))
        body = CALL(Dialog_Text, body);
    VCALL(self, POPUP_SET_SIZE, 0, 0);

    uint32_t length = 0;
    while (((const char *)body)[length])
        length++;
    CALL(String_AssignN, &self->text, body, length);
    length = 0;
    while (((const char *)STR(0x5ebe8c, "<HR>"))[length])
        length++;
    CALL(String_AppendN, &self->text, STR(0x5ebe8c, "<HR>"), length);

    SharedRef style;
    CALL(TextLayout_CreateStyle, &style);
    CALL(TextStyle_SetText, style.obj, String_Text(&self->text));
    TextStyle *object = style.obj;
    object->font = CALL(Language_AdjustId, 1);
    ((TextStyle *)style.obj)->width = self->popup.width - 8;
    ((TextStyle *)style.obj)->bold = 1;
    CALL(TextStyle_SetSize, style.obj, 18);
    void *layout = (uint8_t *)self + 0x48;   /* text_style, which the header struct puts at 0x45 */
    ((TextStyle *)style.obj)->min_line_height = 8;
    VCALL(layout, TEXTLAYOUT_SET_STYLE, style.obj);
    VCALL(layout, TEXTLAYOUT_ARRANGE_ROWS);
    uint32_t surface = VCALL(layout, 8);
    VCALL(surface, SURFACE_GET_SIZE, &text, &tall);
    VCALL(self, POPUP_SET_SIZE, text, tall + 12);

    style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    if (style.next) {
        if (style.next == &style) {
            if (style.obj)
                VCALL(style.obj, 0, 1);
        } else {
            /* aligned(1): the links are re-read even if the first store clips them */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, style.next, 0xc) = (uint32_t)style.prev;
            FIELD(link_t, style.prev, 8) = (uint32_t)style.next;
        }
    }
    self->popup.fade = 0x100;
}

/* the text's size, written into the original frame */
typedef struct TextSizeFrame {
    uint8_t unused[0xc];
    int32_t width;
    int32_t height;
} TextSizeFrame;

/* draws the dialog's laid out text centred in the window, a little below the middle */
GAME_FN(0x488080, THISCALL, uint32_t, Dialog_DrawText, (Dialog *self, Surface *target)) {
    TextSizeFrame *frame = (TextSizeFrame *)(uintptr_t)guest_frame();
    void *layout = (uint8_t *)self + 0x48;   /* text_style, which the header struct puts at 0x45 */
    uint32_t text = VCALL(layout, 8);
    VCALL(text, SURFACE_GET_SIZE, &frame->width, &frame->height);
    int32_t y = self->popup.y - self->popup.height / 2 + 6;
    int32_t x = self->popup.x - frame->width / 2;
    return VCALL(target, SURFACE_COPY_KEYED, text, x, y, 0, 0, 0);
}

/* Updates the fade, then the text style object while the fade is idle. */
GAME_FN(0x4880e0, THISCALL, void, Dialog_Update, (void *self)) {
    CALL(Popup_UpdateFade, self);
    if (FIELD(uint32_t, self, 0x14) != 0) {
        return;
    }
    void *style = (uint8_t *)self + 0x48;
    uint32_t *vtbl = *(uint32_t **)style;
    CALL_THIS(vtbl[4], style, 1);
}

/* calls virtual method 0x34 if field 0x14 is set, else virtual 0x30 then helper Dialog_DrawText */
GAME_FN(0x488100, THISCALL, uint32_t, Dialog_Draw, (void *self, uint32_t arg)) {
    uint32_t *vtbl = *(uint32_t **)self;
    if (FIELD(uint32_t, self, 0x14) != 0) {
        return CALL_THIS(vtbl[0x34 / 4], self, arg);
    }
    CALL_THIS(vtbl[0x30 / 4], self, arg, FIELD(uint32_t, self, 0x1c), FIELD(uint32_t, self, 0x20), 0);
    return CALL(Dialog_DrawText, self, arg);
}

/* computes timing fields +0x2c/+0x30 from queried values and the second argument */
GAME_FN(0x488140, THISCALL, uint32_t, Dialog_FitSize, (Dialog *self, uint32_t unused, uint32_t extra)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint8_t *inner = (uint8_t *)self + 0x5c;
    uint32_t *list, *entry;
    uint32_t index, width, spacing, margin, total;

    *(uint32_t *)(fr + 0x8) = 0;

    /* which of the dialog's entries to measure */
    index = 0;
    VCALL(FIELD(uint32_t *, self, 0xac), 0, fr + 0x8);
    index = *(uint32_t *)(fr + 0x8);

    VCALL(inner, 8, index, 0xffffffff);
    FIELD(uint32_t *, inner, 0x28)[index] = 0;

    list = FIELD(uint32_t *, inner, 0x60);
    entry = (uint32_t *)list[index * 2 + 1];
    VCALL(entry, 0x38, fr + 0xc, fr + 0x10);

    width = *(uint32_t *)(fr + 0xc);
    spacing = FIELD(uint32_t *, self, 0x64)[1];
    FIELD(uint32_t, self, 0x2c) = width - (uint32_t)((int32_t)(spacing << 1) / 1000);

    margin = FIELD(uint32_t, self, 0x44) != 0 ? 0x28 : 0;
    total = margin + extra;
    FIELD(uint32_t, self, 0x30) = (total & 1) + total;
    return total;
}

/* the slots of the original frame the calls below write into */
typedef struct HitFrame {
    uint8_t unused[0x10];
    int32_t slot;
    int32_t mouse_y;
    int32_t split;
    int32_t mouse_x;
    int32_t width;
    int32_t height;
} HitFrame;

/* whether the pointer is on an opaque pixel of the upper or lower half's picture */
GAME_FN(0x4881e0, THISCALL, int32_t, Dialog_HitTest, (Dialog *self)) {
    HitFrame *frame = (HitFrame *)(uintptr_t)guest_frame();
    Layout *pictures = &self->pictures;

    VCALL(Mouse_Object, 4, &frame->mouse_x, &frame->mouse_y);

    int32_t height = self->popup.height;
    int32_t top = self->popup.y - height / 2;
    frame->slot = 0;
    frame->split = height + top;
    uint32_t image = picture(pictures, &frame->slot);
    VCALL(image, SURFACE_GET_SIZE, &frame->width, &frame->height);
    int32_t left = self->popup.x - frame->width / 2;

    if (frame->mouse_y < frame->split) {
        AssetEntry *entries = (AssetEntry *)pictures->list.names;
        frame->slot = 0;
        int32_t position = entries[0].priority;
        image = picture(pictures, &frame->slot);
        int32_t y = position % 1000 - top + frame->mouse_y;
        int32_t x = frame->mouse_x - left;
        return VCALL(image, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
    }

    /* picture() written out: here the original reads the slot mapper before it writes the slot */
    AssetEntry *entries = (AssetEntry *)pictures->list.names;
    void *mapper = pictures->list.ref.obj;
    frame->slot = 1;
    int32_t position = entries[1].priority;
    VCALL(mapper, 0, &frame->slot);
    VCALL(pictures, 8, frame->slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame->slot] = 0;
    image = (uint32_t)((OwnedPtr *)pictures->list.images.first)[frame->slot].ptr;
    int32_t y = position - frame->split + frame->mouse_y;
    int32_t x = frame->mouse_x - left;
    return VCALL(image, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
}

/* draws a wheel's window (the first picture, turned by its position) and the frame below it */
GAME_FN(0x488350, THISCALL, uint32_t, Dialog_DrawWindow, (uint8_t *self, uint32_t dst, uint32_t unused, int y, uint8_t *offset))
{
    if (offset) y += FIELD(int, offset, 4);
    int size = FIELD(int, self, 0x30), i = 0, w, h;
    y -= size / 2;
    int bottom = size + y;
    uint8_t *list = self + 0x5c;
    PICTURE_SIZE(picture(list, &i), &w, &h);
    int x = FIELD(int, self, 0x1c) - w / 2, turned = FIELD(int, FIELD(uint32_t, self, 0x64), 4) % 1000;
    struct rect part = { 0, 0, w, FIELD(int, self, 0x30) + turned };
    i = 0;
    uint32_t pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x, y - turned, &part);
    i = 1;
    int up = FIELD(int, FIELD(uint32_t, self, 0x64), 0xc);
    pic = picture(list, &i);
    return DRAW_PICTURE(dst, pic, x, bottom - up, 0);
}

typedef struct { int32_t x, y; } Offset;

/* a shift by 16 that keeps the sign */
static uint32_t Sar16(uint32_t x) {
    return x & 0x80000000u ? x >> 16 | 0xffff0000u : x >> 16;
}

/* The window slides in from above while it opens and drops away while it closes: draws it at that offset. */
GAME_FN(0x4884c0, THISCALL, uint32_t, Dialog_DrawSliding, (Popup *self, uint32_t dst)) {
    Offset *offset = (Offset *)guest_frame();
    int32_t fade = self->fade;
    uint32_t y;

    offset->x = 0;

    if (fade <= 0) {
        uint32_t angle = (uint32_t)((int32_t)((uint32_t)fade + 0x100) / 2) - 0x80;
        y = Sar16((uint32_t)Math_Cosines[angle & 0x1ff] * 600) - 600;
    } else {
        uint32_t left = 0x100 - (uint32_t)fade;
        if ((int32_t)left < 0x80) {
            y = (uint32_t)((int32_t)((left * 3 - 0x180) * 5 * 5 * 8) / 128);
        } else {
            y = Sar16((0 - (uint32_t)Math_Cosines[(left * 2 + 0x80) & 0x1ff]) << 5);
        }
    }

    offset->y = y;

    return VCALL(self, 0x30, dst, self->x, self->y, offset);
}

GAME_EMPTY_INIT(0x488570, Dialog_StaticInit)
