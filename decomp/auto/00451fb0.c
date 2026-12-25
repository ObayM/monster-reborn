#include "../pictures.h"
#include "../types/screen_effect.h"

static int32_t Sar32(int32_t value, unsigned count) {
    uint32_t bits = (uint32_t)value;
    if (bits & 0x80000000u) {
        return (int32_t)((bits >> count) | (~0u << (32u - count)));
    }
    return (int32_t)(bits >> count);
}

/* draws the growing, fading click mark */
GAME_FN(0x451fb0, THISCALL, void, ClickEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    uint32_t pictures = ClickEffect_Pictures;
    if (pictures == 0) {
        return;
    }

    struct {
        uint8_t unused[8];
        uint32_t slot;          /* 0x08 */
        int32_t width;          /* 0x0c */
        int32_t height;         /* 0x10 */
        int32_t size[2];        /* 0x14 */
    } *scratch = (void *)guest_frame();

    int32_t time = self->time;
    int32_t alpha = Sar32(Math_Cosines[(time / 2) & 0x1ff], 8);
    if (alpha > 0xff) {
        alpha = 0xff;
    }
    uint32_t scale = (uint32_t)time << 8;

    uint32_t pool = FIELD(uint32_t, (void *)pictures, 0x50);
    scratch->slot = 0;
    VCALL((void *)pool, 0, &scratch->slot);
    uint32_t slot = scratch->slot;
    VCALL((void *)pictures, 0x08, slot, 0xffffffffu);

    uint32_t slot_flags = FIELD(uint32_t, (void *)pictures, 0x28);
    slot = scratch->slot;
    FIELD(uint32_t, (void *)slot_flags, slot * 4) = 0;

    uint32_t entries = FIELD(uint32_t, (void *)pictures, 0x60);
    uint32_t picture = FIELD(uint32_t, (void *)entries, slot * 8 + 4);
    VCALL((void *)picture, 0x38, &scratch->width, &scratch->height);
    int32_t width = scratch->width;
    int32_t height = scratch->height;
    uint32_t scaled_width = (uint32_t)width * scale;
    uint32_t scaled_height = (uint32_t)height * scale;

    pictures = ClickEffect_Pictures;
    scratch->slot = 0;
    int32_t draw_width = Sar32((int32_t)scaled_width, 16);
    int32_t draw_height = Sar32((int32_t)scaled_height, 16);
    scratch->size[0] = draw_width;
    scratch->size[1] = draw_height;

    pool = FIELD(uint32_t, (void *)pictures, 0x50);
    VCALL((void *)pool, 0, &scratch->slot);
    slot = scratch->slot;
    VCALL((void *)pictures, 0x08, slot, 0xffffffffu);

    slot_flags = FIELD(uint32_t, (void *)pictures, 0x28);
    slot = scratch->slot;
    FIELD(uint32_t, (void *)slot_flags, slot * 4) = 0;

    /* volatile: both are read before either is used */
    int32_t pic_width = *(volatile int32_t *)&scratch->size[0];
    int32_t pic_height = *(volatile int32_t *)&scratch->size[1];
    uint32_t top = FIELD(uint32_t, self, 0x18) - (uint32_t)(pic_height / 2);
    uint32_t left = FIELD(uint32_t, self, 0x14) - (uint32_t)(pic_width / 2);

    entries = FIELD(uint32_t, (void *)pictures, 0x60);
    picture = FIELD(uint32_t, (void *)entries, slot * 8 + 4);
    VCALL((void *)target, 0x20, picture, left, top, alpha, 0, scratch->size, 0);
}
