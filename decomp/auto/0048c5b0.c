#include "../pictures.h"
#include "../types/tutorial.h"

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
