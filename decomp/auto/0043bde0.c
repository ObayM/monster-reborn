#include "../decomp.h"

#define S32(off) FIELD(int32_t, self, off)

/* (v - min) scaled into the track of width w, rounded; or the dragged position */
static int32_t Knob_43bde0(uint8_t *self, int32_t w) {
    if (S32(0x2c) == 3) {
        return S32(0x30);
    }
    int32_t span = (int32_t)(FIELD(uint32_t, self, 0x5c) - FIELD(uint32_t, self, 0x58));
    int32_t prod = (int32_t)((FIELD(uint32_t, self, 0x54) - FIELD(uint32_t, self, 0x58)) * (uint32_t)w);
    return (int32_t)((uint32_t)(span / 2) + (uint32_t)prod) / span;
}

static uint32_t Image_43bde0(uint8_t *self, uint32_t index) {
    return FIELD(uint32_t, FIELD(uint32_t, self, 0xc4), index * 8 + 4);
}

static uint32_t Select_43bde0(uint8_t *self, uint32_t *index) {
    uint32_t dir = FIELD(uint32_t, self, 0xb4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dir, 0), 0), dir, index);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x64), 8), self + 0x64, *index, 0xffffffffu);
    return FIELD(uint32_t, self, 0x8c);
}

/* draws a slider: the bar, its knob (a turning one in style 1) and the two arrow buttons */
GAME_FN(0x43bde0, THISCALL, uint32_t, ScrollBar_Draw, (uint8_t *self, uint32_t ctx))
{
    if (FIELD(uint8_t, self, 0x3c) == 0) return 0;

    uint32_t list = (uint32_t)(uintptr_t)(self + 0x64);
    uint32_t left = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
    uint32_t y = FIELD(uint32_t, self, 0x20) + FIELD(uint32_t, self, 0x1c);

    int32_t width, height;
    uint32_t image = CALL(ImageList_Get, list, 0);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, image, 0), 0x38), image, &width, &height);
    image = CALL(ImageList_Get, list, 0);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ctx, 0), 0x4c), ctx, image,
              FIELD(uint32_t, self, 0x14) - (uint32_t)(width / 2), y, 0, 0, 0);

    uint32_t style = FIELD(uint32_t, self, 0xf0);
    if (style == 1) {
        uint32_t w2, h2;
        image = CALL(ImageList_Get, list, 1);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, image, 0), 0x38), image, &w2, &h2);

        int32_t track = (int32_t)(FIELD(uint32_t, self, 0x4c) - FIELD(uint32_t, self, 0x48));
        int32_t half = track / 2;
        int32_t val = (int32_t)((uint32_t)Knob_43bde0(self, track) - (uint32_t)half);
        int32_t turn = (int32_t)((uint32_t)val << 7) / half;
        int32_t bob = (int32_t)((uint32_t)GAME_VAR(int32_t, ADDR(Math_Cosines) + (turn & 0x1ff) * 4) << 3) >> 16;
        uint32_t knob = (uint32_t)Knob_43bde0(self, track);

        image = CALL(ImageList_Get, list, 1);
        uint32_t x = (uint32_t)(S32(0x48) / 2) + knob + left + FIELD(uint32_t, self, 0x44);
        CALL(Sprite_DrawRotScaled, ctx, image, x, (uint32_t)bob + y + 0x3d, val / -14, 0x10000, 0x10000, 0);
    } else {
        uint32_t clip[4];
        clip[3] = 600;
        clip[0] = 0;
        clip[1] = 0;
        clip[2] = FIELD(uint32_t, self, 0x4c) + left + FIELD(uint32_t, self, 0x44);
        uint32_t *rect = style == 6 ? clip : 0;

        int32_t res = FIELD(int32_t, FIELD(uint32_t, self, 0x6c), 0xc);
        uint32_t knob = (uint32_t)Knob_43bde0(self, (int32_t)(FIELD(uint32_t, self, 0x4c) - FIELD(uint32_t, self, 0x48)));

        uint32_t index = 1;
        uint32_t used = Select_43bde0(self, &index);
        FIELD(uint32_t, used, index * 4) = 0;

        uint32_t x = knob - (uint32_t)(res / 1000) + left + FIELD(uint32_t, self, 0x44);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ctx, 0), 0x4c), ctx, Image_43bde0(self, index),
                  x, y - (uint32_t)(res % 1000), 0, 0, rect);
    }

    /* the left arrow, lit while hovered or held */
    uint32_t index = ((S32(0x28) == -1) + (S32(0x24) == -1)) * 2 + 2;
    int32_t res = FIELD(int32_t, FIELD(uint32_t, self, 0x6c), index * 8 + 4);
    uint32_t used = Select_43bde0(self, &index);
    FIELD(uint32_t, used, index * 4) = 0;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ctx, 0), 0x4c), ctx, Image_43bde0(self, index),
              left - (uint32_t)(res / 1000), y - (uint32_t)(res % 1000), 0, 0, 0);

    index = ((S32(0x28) == 1) + (S32(0x24) == 1)) * 2 + 3;
    res = FIELD(int32_t, FIELD(uint32_t, self, 0x6c), index * 8 + 4);
    used = Select_43bde0(self, &index);
    FIELD(uint32_t, used, index * 4) = 0;
    uint32_t x = left - (uint32_t)(res / 1000) + FIELD(uint32_t, self, 0x4c) + FIELD(uint32_t, self, 0x44);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ctx, 0), 0x4c), ctx, Image_43bde0(self, index),
              x, y - (uint32_t)(res % 1000), 0, 0, 0);

    return 0;
}
