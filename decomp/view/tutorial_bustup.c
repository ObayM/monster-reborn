/* The character who talks in the tutorial */
#include "../pictures.h"
#include "../types/tutorial.h"

/* constructor: runs base initializers, sets vtables and default fields */
GAME_FN(0x48cae0, THISCALL, void *, TutorialBustUp_Construct, (TutorialBustUp *self, uint32_t side)) {
    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, &self->pictures.list);

    self->pictures.list.images.alloc = (uint8_t)side;
    self->pictures.list.images.first = NULL;
    self->pictures.list.images.last = NULL;
    self->pictures.list.images.end = NULL;
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;
    self->pictures.name.alloc = (uint8_t)side;
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    self->object.vtbl = ADDR(TutorialBustUp_Vtable);
    self->object.layer = 0x700;
    self->slide = 0;
    self->frame = 0;
    self->blink_time = 0;
    self->unknown_24 = 0;

    CALL(TutorialBustUp_SetSide, self, side);
    self->shown = 0;

    return self;
}

/* returns 1 if the low byte of slide is nonzero, else 0 */
GAME_FN(0x48cba0, THISCALL, uint32_t, TutorialBustUp_IsShown, (TutorialBustUp *self)) {
    return FIELD(uint8_t, self, 0x14) != 0;
}

GAME_DELETE(0x48cbb0, TutorialBustUp_Delete, TutorialBustUp_Destruct)

/* selects the left or right bustup tutorial file, loads it, and records the selection */
GAME_FN(0x48cbd0, THISCALL, uint32_t, TutorialBustUp_SetSide, (TutorialBustUp *self, int32_t side)) {
    uint32_t path;
    if (side == 0) {
        path = STR(0x5ec834, "tutorial/bustup_l.txt");
    } else if (side == 1) {
        path = STR(0x5ec81c, "tutorial/bustup_r.txt");
    } else {
        path = ORIG_STACK(uint32_t, 8 + side * 4);
    }

    uint32_t result = CALL(ImageList_LoadGameFile, &self->pictures.list, path);
    self->side = side;
    self->shown = 1;
    return result;
}

/* moves the picture in or out, ticks the animation frame and resets the blink timer at random */
GAME_FN(0x48cc10, THISCALL, uint32_t, TutorialBustUp_Update, (TutorialBustUp *self)) {
    if (self->shown == 0) {
        uint32_t slide = (uint32_t)self->slide;
        uint32_t amount = (self->slide > 0) ? 0x10u : 0u;
        self->slide = (int32_t)(slide - amount);
    } else {
        uint32_t slide = (uint32_t)self->slide;
        uint32_t amount = (self->slide < 0x100) ? 0x10u : 0u;
        self->slide = (int32_t)(slide + amount);
    }

    self->frame = (self->frame + 1) & 0xff;
    self->blink_time = self->blink_time + 1;

    uint32_t r = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister));
    r &= 0x3f;
    if (r == 0)
        self->blink_time = 0;
    return r;
}

/* the original's stack frame */
typedef struct {
    uint8_t unknown_00[0x10];
    int32_t x;                  /* 0x10  where the character stands */
    int32_t y;                  /* 0x14 */
    int32_t eyes;               /* 0x18  0 open, 1 and 2 are the halves of the picture */
    int32_t width;              /* 0x1c */
    int32_t unknown_20;
    int32_t height;             /* 0x24 */
    struct rect part;           /* 0x28 */
    int32_t frames[8];          /* 0x38  which half each step of the blink or the mouth shows */
    int32_t unknown_58;
    int32_t i;                  /* 0x5c  the picture to draw */
} BustUpFrame;

/* a shift that keeps the sign */
static int32_t shift_right(int32_t x, int bits) {
    uint32_t u = x;
    if (x >= 0)
        return u >> bits;
    return ~(~u >> bits);
}

/* divides by 0x10000 towards zero */
static int32_t from_fixed(uint32_t x) {
    return shift_right(x + ((int32_t)x < 0 ? 0xffffu : 0), 16);
}

/* picture() of pictures.h, except that the number is only read back once */
static uint32_t layout_picture(Layout *layout, uint32_t loader, int32_t *i) {
    VCALL(loader, 0, i);
    int32_t n = *i;
    VCALL(layout, 8, n, -1);
    FIELD(uint32_t, FIELD(uint32_t, layout, 0x28), n * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, layout, 0x60), n * 8 + 4);
}

/* takes the picture's own rect, cut to its upper half for 1 and its lower half otherwise */
#define HALF_PICTURE(image, which) \
    do { \
        Surface *surface = (Surface *)(image); \
        frame->part.left = surface->clip_left; \
        frame->part.top = surface->clip_top; \
        frame->part.right = surface->clip_right; \
        frame->part.bottom = surface->clip_bottom; \
        int32_t middle = frame->part.bottom / 2; \
        if ((which) == 1) \
            frame->part.bottom = middle; \
        else \
            frame->part.top = middle; \
    } while (0)

/* Draws the character sliding in from the near side of the screen, with blinking eyes and a moving mouth */
GAME_FN(0x48cc80, THISCALL, void, TutorialBustUp_Draw, (TutorialBustUp *self, Surface *dst)) {
    if (self->slide <= 0x10)
        return;

    BustUpFrame *frame = (BustUpFrame *)guest_frame();
    int32_t *slot = &frame->i;

    PICTURE_SIZE(CALL(ImageList_Get, &self->pictures, 0), &frame->width, &frame->height);

    int32_t at = FIELD(int32_t, self->pictures.list.names, 4);    /* x * 1000 + y */
    int32_t left = at / 1000;
    int32_t y = at % 1000;
    frame->y = y;

    int32_t width = frame->width;
    int32_t middle = width / 2 + left;
    uint32_t away = 0x10000 - EASE((uint32_t)(self->slide / 2) - 0x80);
    int32_t offset;
    if (middle < 400)
        offset = 0 - from_fixed(away * (uint32_t)(left + width));
    else
        offset = from_fixed(away * (uint32_t)(800 - left));
    int32_t x = left + offset;
    frame->x = x;
    uint32_t table = FIELD(uint32_t, dst, 0);    /* read before the picture is fetched */
    uint32_t body = CALL(ImageList_Get, &self->pictures, 0);
    CALL_THIS(FIELD(uint32_t, table, 0x4c), dst, body, x, y, 0, 0, 0);

    frame->frames[1] = 2;
    frame->frames[2] = 2;
    frame->frames[0] = 1;
    frame->frames[3] = 1;
    int32_t eyes;
    if ((int32_t)self->blink_time < 4)
        eyes = FIELD(int32_t, frame->frames, self->blink_time * 4);
    else
        eyes = 0;
    frame->eyes = eyes;

    HALF_PICTURE(CALL(ImageList_Get, &self->pictures, 1), eyes);
    if (eyes != 0) {
        uint32_t names = self->pictures.list.names;
        uint32_t loader = FIELD(uint32_t, &self->pictures, 0x50);
        *slot = 1;
        int32_t place = FIELD(int32_t, names, 0xc);
        uint32_t image = layout_picture(&self->pictures, loader, slot);
        DRAW_PICTURE(dst, image, place / 1000 + x, place % 1000 + y, &frame->part);
    }

    uint32_t lids = FIELD(uint32_t, &self->pictures, 0x50);    /* read before the number is written, like the ones below */
    *slot = 2;
    HALF_PICTURE(layout_picture(&self->pictures, lids, slot), eyes);
    if (eyes != 0) {
        uint32_t names = self->pictures.list.names;
        uint32_t loader = FIELD(uint32_t, &self->pictures, 0x50);
        *slot = 2;
        int32_t place = FIELD(int32_t, names, 0x14);
        uint32_t image = layout_picture(&self->pictures, loader, slot);
        DRAW_PICTURE(dst, image, place / 1000 + x, place % 1000 + y, &frame->part);
    }

    if (!self->unknown_24)
        return;

    frame->frames[1] = 1;
    frame->frames[2] = 1;
    frame->frames[6] = 1;
    frame->frames[7] = 1;
    frame->frames[0] = 0;
    frame->frames[3] = 2;
    frame->frames[4] = 2;
    frame->frames[5] = 2;
    int32_t mouth = frame->frames[self->frame & 7];

    uint32_t lips = FIELD(uint32_t, &self->pictures, 0x50);
    *slot = 3;
    HALF_PICTURE(layout_picture(&self->pictures, lips, slot), mouth);
    if (mouth == 0)
        return;

    uint32_t names = self->pictures.list.names;
    *slot = 3;
    int32_t place = FIELD(int32_t, names, 0x1c);
    uint32_t loader = FIELD(uint32_t, &self->pictures, 0x50);
    uint32_t image = layout_picture(&self->pictures, loader, slot);
    DRAW_PICTURE(dst, image, place / 1000 + x, place % 1000 + y, &frame->part);
}
