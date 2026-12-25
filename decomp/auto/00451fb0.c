#include "../pictures.h"
#include "../types/std.h"

static int32_t Sar32(int32_t value, unsigned count) {
    uint32_t bits = (uint32_t)value;
    if (bits & 0x80000000u) {
        return (int32_t)((bits >> count) | (~0u << (32u - count)));
    }
    return (int32_t)(bits >> count);
}

/* updates a transformed effect/position through the global manager */
GAME_FN(0x451fb0, THISCALL, void, ClickEffect_Draw, (uint32_t self, uint32_t target)) {
    uint32_t pictures = ClickEffect_Pictures;
    if (pictures == 0) {
        return;
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    int32_t angle = FIELD(int32_t, (void *)self, 0x10);
    uint32_t turn = (uint32_t)(angle / 2) & 0x1ff;
    int32_t alpha = Sar32(Math_Cosines[turn], 8);
    if (alpha > 0xff) {
        alpha = 0xff;
    }
    uint32_t scale = (uint32_t)angle << 8;

    uint32_t pool = FIELD(uint32_t, (void *)pictures, 0x50);
    *(volatile uint32_t *)(frame + 0x08) = 0;
    VCALL((void *)pool, 0, frame + 0x08);
    uint32_t slot = *(volatile uint32_t *)(frame + 0x08);
    VCALL((void *)pictures, 0x08, slot, 0xffffffffu);

    uint32_t slot_flags = FIELD(uint32_t, (void *)pictures, 0x28);
    slot = *(volatile uint32_t *)(frame + 0x08);
    FIELD(uint32_t, (void *)slot_flags, slot * 4) = 0;

    uint32_t entries = FIELD(uint32_t, (void *)pictures, 0x60);
    uint32_t picture = FIELD(uint32_t, (void *)entries, slot * 8 + 4);
    VCALL((void *)picture, 0x38, frame + 0x0c, frame + 0x10);
    int32_t width = *(volatile int32_t *)(frame + 0x0c);
    int32_t height = *(volatile int32_t *)(frame + 0x10);
    uint32_t scaled_width = (uint32_t)width * scale;
    uint32_t scaled_height = (uint32_t)height * scale;

    pictures = ClickEffect_Pictures;
    *(volatile uint32_t *)(frame + 0x08) = 0;
    int32_t draw_width = Sar32((int32_t)scaled_width, 16);
    int32_t draw_height = Sar32((int32_t)scaled_height, 16);
    *(volatile int32_t *)(frame + 0x14) = draw_width;
    *(volatile int32_t *)(frame + 0x18) = draw_height;

    pool = FIELD(uint32_t, (void *)pictures, 0x50);
    VCALL((void *)pool, 0, frame + 0x08);
    slot = *(volatile uint32_t *)(frame + 0x08);
    VCALL((void *)pictures, 0x08, slot, 0xffffffffu);

    slot_flags = FIELD(uint32_t, (void *)pictures, 0x28);
    slot = *(volatile uint32_t *)(frame + 0x08);
    FIELD(uint32_t, (void *)slot_flags, slot * 4) = 0;

    int32_t pic_width = *(volatile int32_t *)(frame + 0x14);
    int32_t pic_height = *(volatile int32_t *)(frame + 0x18);
    uint32_t left = FIELD(uint32_t, (void *)self, 0x14) - (uint32_t)(pic_width / 2);
    uint32_t top = FIELD(uint32_t, (void *)self, 0x18) - (uint32_t)(pic_height / 2);

    entries = FIELD(uint32_t, (void *)pictures, 0x60);
    picture = FIELD(uint32_t, (void *)entries, slot * 8 + 4);
    VCALL((void *)target, 0x20, picture, left, top, alpha, 0, frame + 0x14, 0);
}
