#include "../types/surface.h"

static int32_t Asr32(int32_t value, unsigned shift) {
    uint32_t u, r;
    if (shift == 0) return value;
    u = (uint32_t)value;
    r = u >> shift;
    if (value < 0) r |= ~0u << (32u - shift);
    return (int32_t)r;
}

static int32_t Mul32(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* draws the radial ring and blends the selected sprite through the draw routine */
GAME_FN(0x450fd0, THISCALL, uint32_t, BreakEffect_Draw, (uint8_t *self, uint8_t *target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    FIELD(uint32_t, frame, 0x10) = 0;

    uint32_t source = FIELD(uint32_t, self, 0x70);
    uint32_t source_vtbl = FIELD(uint32_t, (uint8_t *)source, 0);
    uint32_t source_fn = FIELD(uint32_t, (uint8_t *)source_vtbl, 0);
    CALL_THIS(source_fn, (uint8_t *)source, frame + 0x10);

    uint32_t index = FIELD(uint32_t, frame, 0x10);
    uint8_t *view = self + 0x20;
    uint32_t view_vtbl = FIELD(uint32_t, view, 0);
    uint32_t view_fn = FIELD(uint32_t, (uint8_t *)view_vtbl, 8);
    CALL_THIS(view_fn, view, index, 0xffffffffu);

    index = FIELD(uint32_t, frame, 0x10);
    uint32_t marks = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (uint8_t *)marks, index * 4u) = 0;

    uint32_t sprites = FIELD(uint32_t, self, 0x80);
    uint32_t sprite = FIELD(uint32_t, (uint8_t *)sprites, index * 8u + 4u);
    uint32_t sprite_vtbl = FIELD(uint32_t, (uint8_t *)sprite, 0);
    uint32_t sprite_get_size = FIELD(uint32_t, (uint8_t *)sprite_vtbl, SURFACE_GET_SIZE);
    FIELD(uint32_t, frame, 0x1c) = sprite;
    CALL_THIS(sprite_get_size, (uint8_t *)sprite, frame + 0x18, frame + 0x14);

    int32_t angle = (int32_t)FIELD(uint32_t, self, 0x10);
    int32_t scale = angle / 8;
    FIELD(uint32_t, frame, 0x10) = (uint32_t)scale;

    for (int32_t i = 0; i < 0xa00; i += 0x200) {
        uint32_t target_vtbl = FIELD(uint32_t, target, 0);
        FIELD(uint32_t, frame, 0x20) = target_vtbl;

        uint32_t turn = (uint32_t)(i / 5);
        uint8_t angle_byte = FIELD(uint8_t, self, 0x10);
        uint32_t low = (uint32_t)(uint8_t)(0xffu - (uint32_t)angle_byte);
        uint32_t packed = (turn & 0xffffff00u) | low;

        uint32_t index1 = (turn - 0x80u) & 0x1ffu;
        uint32_t index2 = turn & 0x1ffu;
        int32_t sample1 = Math_Cosines[index1];
        int32_t sample2 = Math_Cosines[index2];

        int32_t current_scale = (int32_t)FIELD(uint32_t, frame, 0x10);
        int32_t offset1 = Asr32(Mul32(sample1, current_scale), 16);
        int32_t offset2 = Asr32(Mul32(sample2, current_scale), 16);

        int32_t half_height = (int32_t)FIELD(uint32_t, frame, 0x14) / 2;
        int32_t half_width = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;

        uint32_t y = FIELD(uint32_t, self, 0x18) + (uint32_t)offset1 - (uint32_t)half_height;
        uint32_t x = FIELD(uint32_t, self, 0x14) + (uint32_t)offset2 - (uint32_t)half_width;

        uint32_t sprite_arg = FIELD(uint32_t, frame, 0x1c);
        uint32_t draw_vtbl = FIELD(uint32_t, frame, 0x20);
        uint32_t draw_fn = FIELD(uint32_t, (uint8_t *)draw_vtbl, 0xac);
        CALL_THIS(draw_fn, target, sprite_arg, x, y, packed, 0u, 0u, 0u);
    }

    uint32_t spot = (uint32_t)FIELD(uint16_t, self, 0x1c);
    uint32_t seat = (uint32_t)Duel_Seats;
    uint32_t flipped = ((~seat) & 1u) ^ ((~spot) & 1u);
    uint32_t picture_id = ((spot >> 14) & 1u) + flipped * 2u;
    uint32_t param = picture_id * 0x5au;

    uint32_t selected;
    if ((spot & 0x3eu) == 0x16u) {
        selected = CALL(CardArt_GetHandPicture, self + 0xac, param);
    } else {
        selected = CALL(CardArt_GetFieldPicture, self + 0xac, param);
    }

    uint32_t selected_vtbl = FIELD(uint32_t, (uint8_t *)selected, 0);
    uint32_t selected_get_size = FIELD(uint32_t, (uint8_t *)selected_vtbl, SURFACE_GET_SIZE);
    CALL_THIS(selected_get_size, (uint8_t *)selected, frame + 0x18, frame + 0x14);

    int32_t half_angle = (int32_t)FIELD(uint32_t, self, 0x10) / 2;
    uint32_t final_index = ((uint32_t)(half_angle - 0x80)) & 0x1ffu;
    uint32_t cosine = (uint32_t)Math_Cosines[final_index];
    uint32_t alpha = 0x100u - (uint32_t)Asr32((int32_t)cosine, 8);

    int32_t half_y = (int32_t)FIELD(uint32_t, frame, 0x14) / 2;
    int32_t half_x = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
    uint32_t center_y = FIELD(uint32_t, self, 0x18) - (uint32_t)half_y;
    uint32_t center_x = FIELD(uint32_t, self, 0x14) - (uint32_t)half_x;

    return CALL(Wipe_RippleWide, target, selected, center_x, center_y, alpha, 0u, 0xffu, 0u);
}
