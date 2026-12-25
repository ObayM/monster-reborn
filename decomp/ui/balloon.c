/* Speech balloon */
#include "../types/card_info.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/text_layout.h"
#include "../types/tutorial.h"

static inline void Layout_Construct(Layout *layout, uint8_t name_alloc) {
    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = name_alloc;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
}

/* loads from a file, the name is passed by value */
static inline void Layout_Load(Layout *layout, const uint32_t *name) {
    VCALL(layout, 0, name[0], name[1], name[2], name[3]);
}

/* lets go of a name's text */
static inline void Name_Release(char *text) {
    if (!text) return;
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
    else text[-1] = users - 1;
}

GAME_FN(0x48c1b0, THISCALL, uint32_t, Balloon_Construct, (Balloon *self)) {
    /* the empty allocators, whatever is on the original's stack */
    uint8_t name_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t prefix_alloc = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    self->cursor_frame = 0;
    Layout_Construct(&self->pictures, name_alloc);

    TextLayoutRef *text = (TextLayoutRef *)self->text_layout;
    text->layout.obj = NULL;
    text->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    text->layout.prev = NULL;
    text->layout.next = NULL;
    text->vtbl = ADDR(TextLayoutRef_Vtable);

    /* a text layout of its own, from the factory */
    SharedRef made;
    uint32_t result = VCALL(TextLayout_Factory, 4, &made);
    CALL(SharedRef_Assign, &text->layout, result);
    made.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &made);
    made.vtbl = ADDR(BaseRef_Vtable);

    self->vtbl = ADDR(Balloon_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x701;        /* the ScreenObject's layer */

    String name, prefix;
    uint32_t path[4];
    uint32_t name_string = CALL(String_Construct, &name, STR(0x5ec808, "tutorial/popup.txt"), (uint32_t)&name_alloc);
    uint32_t prefix_string = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&prefix_alloc);
    CALL(String_Concat, path, prefix_string, name_string);
    Layout_Load(&self->pictures, path);
    CALL(String_Tidy, &prefix, 1);
    Name_Release(name.text);

    self->active = 0;
    self->option_11 = 0;
    return (uint32_t)self;
}

/* The balloon may close when its text layout says it is done; with option_11 set the second check is skipped. */
GAME_FN(0x48c340, THISCALL, uint32_t, Balloon_IsReady, (Balloon *self)) {
    uint8_t *layout = self->text_layout;
    uint8_t ready = (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layout, 0), 0x14), layout);

    if (ready != 0 && self->option_11 == 0) {
        ready = (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layout, 0), 0x18), layout);
        if (ready == 0) {
            return 0;
        }
    }
    return 1;
}

GAME_DELETE(0x48c380, Balloon_Delete, Balloon_Destruct)

/* a SharedRef with its links as numbers */
typedef struct {
    uint32_t vtbl;
    uint32_t obj;       /* the TextStyle */
    uint32_t next;
    uint32_t prev;
} StyleRef;

/* Shows the balloon at x, y with the given text, laid out to fit the picture it picks. */
GAME_FN(0x48c3a0, THISCALL, void, Balloon_Show,
        (Balloon *self, uint32_t x, uint32_t y, uint32_t text, uint32_t unknown_c0, uint32_t option)) {
    self->option_11 = option;
    self->active = 1;
    self->x = x;
    self->y = y;
    self->unknown_c0 = unknown_c0;

    void *loader = self->pictures.list.ref.obj;
    option = 0;     /* now the number of the picture */
    VCALL(loader, 0, &option);
    VCALL(&self->pictures, 8, option, -1);
    FIELD(uint32_t *, &self->pictures, 0x28)[option] = 0;
    uint32_t image = FIELD(uint32_t *, &self->pictures, 0x60)[option * 2 + 1];
    PICTURE_SIZE(image, &x, &y);

    volatile StyleRef style;    /* read again from memory every time */
    CALL(TextLayout_CreateStyle, &style);
    CALL(TextStyle_SetText, style.obj, text);
    TextStyle *s = (TextStyle *)style.obj;
    s->font = CALL(Language_AdjustId, 1);
    CALL(TextStyle_SetSize, style.obj, 0x18);
    s = (TextStyle *)style.obj;
    s->color = 0x80808;
    int32_t width = x;
    s = (TextStyle *)style.obj;
    s->width = width - 0x40;
    s = (TextStyle *)style.obj;
    VCALL(self->text_layout, TEXTLAYOUT_SET_STYLE, s);
    VCALL(self->text_layout, TEXTLAYOUT_ARRANGE_ROWS);

    style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    uint32_t next = style.next;
    if (next) {
        if (next == (uint32_t)&style) {
            uint32_t obj = style.obj;
            if (obj)
                VCALL(obj, 0, 1);
        } else {
            FIELD(uint32_t, next, 0xc) = style.prev;
            uint32_t prev = style.prev;
            FIELD(uint32_t, prev, 8) = style.next;
        }
    }
}

/* runs one step of the balloon's text layout, and closes it (or clears its skip flag) once a
 * confirm press arrives; returns how often the cursor frame has wrapped around */
GAME_FN(0x48c510, THISCALL, int32_t, Balloon_Update, (Balloon *self)) {
    uint8_t *layout = self->text_layout;  /* the text object the balloon shows */

    VCALL(layout, 0x10, 1);
    if ((uint8_t)VCALL(layout, 0x14) != 0 &&
        (self->option_11 != 0 || (uint8_t)VCALL(layout, 0x18) != 0) &&
        ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) != 0 ||
         (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0)) {
        if ((uint8_t)VCALL(layout, 0x18) != 0) {
            VCALL(layout, 0x1c);
            VCALL(layout, 0x0c);
        } else {
            self->active = 0;
            self->option_11 = 0;
        }
    }

    int32_t next = self->cursor_frame + 1;
    self->cursor_frame = next % 0x24;
    return next / 0x24;
}

/* the original's stack frame */
typedef struct {
    uint8_t unknown_00[0x10];
    int32_t height;                 /* 0x10  of the text or of a small picture */
    int32_t width;                  /* 0x14 */
    int32_t box_height;             /* 0x18 */
    union {
        int32_t box;                /* 0x1c  the number of the balloon picture */
        int32_t left;
    };
    int32_t i;                      /* 0x20  the picture to draw */
    int32_t box_width;              /* 0x24 */
    int32_t shift;                  /* 0x28  from the balloon to its tail */
    struct rect part;               /* 0x2c  of the cursor picture */
    int32_t cursor_frames[12];      /* 0x3c */
} BalloonFrame;

/* picture() of pictures.h, except that the number is read once for both uses at the end */
static uint32_t balloon_picture(Layout *layout, int32_t *i) {
    VCALL(layout->list.ref.obj, 0, i);
    VCALL(layout, 8, *i, -1);
    int32_t n = *i;
    FIELD(uint32_t *, layout, 0x28)[n] = 0;
    return FIELD(uint32_t *, layout, 0x60)[n * 2 + 1];
}

/* The balloon picture, the tail pointing at the speaker, the text and the cursor that asks for a click */
GAME_FN(0x48c5b0, THISCALL, void, Balloon_Draw, (Balloon *self, uint32_t dst)) {
    BalloonFrame *frame = (BalloonFrame *)guest_frame();

    if (!self->active)
        return;

    PICTURE_SIZE(VCALL(self->text_layout, 8), &frame->width, &frame->height);

    int32_t box = 0;
    if (frame->height > FIELD(int32_t, self->pictures.list.names, 0xc))
        box++;
    if (frame->height > FIELD(int32_t, self->pictures.list.names, 4))
        box++;
    frame->box = box;

    uint32_t image = balloon_picture(&self->pictures, &frame->box);
    PICTURE_SIZE(image, &frame->box_width, &frame->box_height);

    frame->left = self->x;
    frame->i = box;
    int32_t top = self->y - frame->box_height / 2;
    image = balloon_picture(&self->pictures, &frame->i);
    VCALL(dst, 0x4c, image, frame->left, top, 0, 0, 0);

    int32_t tail = self->unknown_c0;
    if (tail >= 0) {
        if (tail < 8) {
            frame->i = tail % 4 + 3;
            image = balloon_picture(&self->pictures, &frame->i);
            PICTURE_SIZE(image, &frame->width, &frame->height);

            tail = self->unknown_c0;
            frame->shift = tail & 2 ? frame->box_width - 2 : 2 - frame->width;
            frame->i = tail % 4 + 3;
            image = balloon_picture(&self->pictures, &frame->i);
            uint32_t table = FIELD(uint32_t, dst, 0);
            int32_t y = (self->unknown_c0 & 1 ? 0x20 : -0x20) + frame->box_height / 2 - frame->height / 2 + top;
            int32_t x = frame->shift + frame->left;
            frame->shift = table;    /* the original keeps the table pointer in the same slot */
            CALL_THIS(FIELD(uint32_t, table, 0x4c), dst, image, x, y, 0, 0, 0);
        } else {
            frame->i = tail;
            image = balloon_picture(&self->pictures, &frame->i);
            PICTURE_SIZE(image, &frame->width, &frame->height);

            tail = self->unknown_c0;
            frame->shift = tail > 8 ? frame->box_height - 2 : 2 - frame->height;
            frame->i = tail;
            image = balloon_picture(&self->pictures, &frame->i);
            VCALL(dst, 0x4c, image, frame->box_width / 2 - frame->width / 2 + frame->left, frame->shift + top, 0, 0, 0);
        }
    }

    PICTURE_SIZE(VCALL(self->text_layout, 8), &frame->width, &frame->height);
    uint32_t table = FIELD(uint32_t, dst, 0);    /* read before the text's surface is fetched */
    int32_t y = frame->box_height / 2 - frame->height / 2 + top;
    int32_t x = frame->left + 0x20;
    uint32_t text = VCALL(self->text_layout, 8);
    CALL_THIS(FIELD(uint32_t, table, 0x4c), dst, text, x, y, 0, 0, 0);

    if (!(uint8_t)VCALL(self->text_layout, 0x14))
        return;
    if (!self->option_11 && !(uint8_t)VCALL(self->text_layout, 0x18))
        return;

    frame->i = 7;
    image = balloon_picture(&self->pictures, &frame->i);
    PICTURE_SIZE(image, &frame->width, &frame->height);

    int32_t step = self->cursor_frame / 3 % 12;
    frame->cursor_frames[0] = 0;
    frame->cursor_frames[1] = 0;
    frame->cursor_frames[2] = 0;
    frame->cursor_frames[3] = 1;
    frame->cursor_frames[4] = 2;
    frame->cursor_frames[5] = 3;
    frame->cursor_frames[6] = 4;
    frame->cursor_frames[7] = 5;
    frame->cursor_frames[8] = 5;
    frame->cursor_frames[9] = 5;
    frame->cursor_frames[10] = 5;
    frame->cursor_frames[11] = 5;

    frame->part.left = 0;
    frame->i = 7;
    int32_t cell = frame->cursor_frames[step];
    frame->part.top = cell * frame->height / 6;
    frame->part.right = frame->width;
    frame->part.bottom = (cell + 1) * frame->height / 6;

    int32_t at = FIELD(int32_t, self->pictures.list.names, 7 * 8 + 4);   /* x * 1000 + y */
    image = balloon_picture(&self->pictures, &frame->i);
    VCALL(dst, 0x4c, image, frame->left - at / 1000 + frame->box_width, top - at % 1000 + frame->box_height,
          &frame->part, 0, 0);
}
