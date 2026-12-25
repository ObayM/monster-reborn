#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/surface.h"

/* the deck being shuffled */
typedef struct ShuffleEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x0c];
    uint32_t place;             /* 0x10 */
    int32_t time;               /* 0x14 */
    Layout pictures;            /* 0x18  0 is the deck, 1..5 the cards flickering over it */
} ShuffleEffect;
_Static_assert(offsetof(ShuffleEffect, pictures) == 0x18, "ShuffleEffect");

typedef struct ShuffleScratch {
    uint8_t unknown_00[0x10];
    uint32_t number;            /* 0x10  the picture to load, and later the x of the place */
    uint32_t place_y;           /* 0x14 */
    uint32_t height;            /* 0x18 */
    uint32_t width;             /* 0x1c */
    uint32_t cards_width;       /* 0x20 */
    union {
        uint32_t picture;
        uint32_t factor;
    } cards;                    /* 0x24 */
    uint32_t growth;            /* 0x28 */
    uint32_t cards_height;      /* 0x2c */
    uint32_t size[2];           /* 0x30  the width and height drawn at */
} ShuffleScratch;

static int32_t ShuffleEffect_Half(int32_t value)
{
    return value / 2;
}

static int32_t ShuffleEffect_Div256(int32_t value)
{
    return value / 256;
}

/* has the list load the picture for the number, then marks it as just used */
static uint32_t ShuffleEffect_Load(ShuffleEffect *self, ShuffleScratch *scratch)
{
    void *picker = self->pictures.list.ref.obj;
    uint32_t index;

    VCALL(picker, 0, &scratch->number);
    index = scratch->number;
    VCALL(&self->pictures, 8, index, 0xffffffff);
    index = scratch->number;
    ((int32_t *)FIELD(uint32_t, &self->pictures, 0x28))[index] = 0;
    return index;
}

static uint32_t ShuffleEffect_Picture(ShuffleEffect *self, uint32_t index)
{
    return (uint32_t)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
}

static void ShuffleEffect_GetSize(uint32_t picture, uint32_t *width, uint32_t *height)
{
    VCALL(picture, SURFACE_GET_SIZE, width, height);
}

static uint32_t ShuffleEffect_DrawPicture(Surface *dst, uint32_t picture, uint32_t x, uint32_t y)
{
    return VCALL(dst, 0x4c, picture, x, y, 0, 0, 0);
}

static uint32_t ShuffleEffect_DrawScaled(Surface *dst, uint32_t picture, uint32_t x, uint32_t y,
                                         uint32_t scale, uint32_t *size)
{
    return VCALL(dst, SURFACE_DRAW_FADED, picture, x, y, scale, 0, size, 0);
}

/* draws the deck in the middle with cards flickering over it, or flying to or from its place */
GAME_FN(0x453560, THISCALL, uint32_t, ShuffleEffect_Draw, (ShuffleEffect *self, Surface *dst))
{
    ShuffleScratch *scratch = (ShuffleScratch *)guest_frame();
    uint32_t center_x = GAME_VAR(uint32_t, 0x5db570);
    uint32_t index;
    uint32_t picture;
    int32_t time;

    scratch->number = 0;
    scratch->size[0] = center_x;

    index = ShuffleEffect_Load(self, scratch);
    picture = ShuffleEffect_Picture(self, index);
    ShuffleEffect_GetSize(picture, &scratch->width, &scratch->height);

    time = self->time;
    scratch->number = (uint32_t)((time / 8) % 5 + 1);

    index = ShuffleEffect_Load(self, scratch);
    picture = ShuffleEffect_Picture(self, index);
    scratch->cards.picture = picture;
    ShuffleEffect_GetSize(picture, &scratch->cards_width, &scratch->cards_height);

    time = self->time;
    if (time >= 0x40 && time <= 0x100) {
        if ((time & 0x3f) == 0) {
            CALL(Sound_Play, 0x1000000f, 0);
        }

        scratch->number = 0;
        ShuffleEffect_Load(self, scratch);

        {
            int32_t width = (int32_t)scratch->width;
            int32_t height = (int32_t)scratch->height;
            uint32_t x = center_x - (uint32_t)ShuffleEffect_Half(width);
            uint32_t y = 300 - (uint32_t)ShuffleEffect_Half(height);

            ShuffleEffect_DrawPicture(dst, ShuffleEffect_Picture(self, scratch->number), x, y);
        }

        {
            int32_t cards_width = (int32_t)scratch->cards_width;
            int32_t height = (int32_t)scratch->height;
            uint32_t x = center_x - (uint32_t)ShuffleEffect_Half(cards_width);
            uint32_t y = 326 - (uint32_t)ShuffleEffect_Half(height);

            return ShuffleEffect_DrawPicture(dst, scratch->cards.picture, x, y);
        }
    } else {
        uint64_t place = CALL64(Place_GetScreenPos, self->place, 0xd, 0);
        int32_t now = self->time;
        uint32_t place_x = (uint32_t)place;
        uint32_t place_y = (uint32_t)(place >> 32);
        uint32_t away;
        uint32_t growth;
        int32_t half_growth;
        uint32_t factor;
        uint32_t product;
        int32_t offset_x;
        int32_t offset_y;
        uint32_t middle_y;
        int32_t zoom;
        uint32_t middle_x;
        int32_t draw_width;
        int32_t draw_height;
        uint32_t x;
        uint32_t y;

        scratch->number = place_x;
        scratch->place_y = place_y;

        away = (now > 0x100) ? 0x140 - (uint32_t)now : (uint32_t)now;
        growth = away * 4;
        scratch->growth = growth;

        half_growth = ShuffleEffect_Half((int32_t)growth);
        factor = 0x100 - growth;

        product = (place_x - center_x) * factor;
        scratch->cards.factor = factor;
        scratch->number = 0;

        offset_x = ShuffleEffect_Div256((int32_t)product);
        product = (place_y - 0x12c) * factor;
        offset_y = ShuffleEffect_Div256((int32_t)product);

        middle_y = 0x12c + (uint32_t)offset_y;
        zoom = half_growth + 0x80;

        product = (uint32_t)zoom * scratch->width;
        scratch->size[0] = (uint32_t)ShuffleEffect_Div256((int32_t)product);

        product = (uint32_t)zoom * scratch->height;
        scratch->size[1] = (uint32_t)ShuffleEffect_Div256((int32_t)product);

        middle_x = center_x + (uint32_t)offset_x;

        ShuffleEffect_Load(self, scratch);

        draw_width = (int32_t)scratch->size[0];
        draw_height = (int32_t)scratch->size[1];
        x = middle_x - (uint32_t)ShuffleEffect_Half(draw_width);
        y = middle_y - (uint32_t)ShuffleEffect_Half(draw_height);
        growth = scratch->growth;

        picture = ShuffleEffect_Picture(self, scratch->number);

        return ShuffleEffect_DrawScaled(dst, picture, x, y, growth, scratch->size);
    }
}
