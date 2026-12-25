#include "../decomp.h"

/* Draws the slider arrows and knob, splitting their layout values into whole and thousandth parts. */
static uint8_t bd_rd8(uint32_t addr, uint32_t off) {
    return FIELD(uint8_t, (void *)(uintptr_t)addr, off);
}

static uint32_t bd_rd32(uint32_t addr, uint32_t off) {
    return FIELD(uint32_t, (void *)(uintptr_t)addr, off);
}

static void bd_wr32(uint32_t addr, uint32_t off, uint32_t val) {
    FIELD(uint32_t, (void *)(uintptr_t)addr, off) = val;
}

GAME_FN(0x48bd00, THISCALL, uint32_t, VolumeSlider_Draw, (uint32_t self, uint32_t target)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (bd_rd8(self, 0x3c) == 0) {
        return 0;
    }

    uint32_t pictures = bd_rd32(self, 0x64);
    uint32_t reported_part = bd_rd32(self, 0x28);
    uint32_t left_value = bd_rd32(bd_rd32(pictures, 8), 0x54);
    FIELD(uint32_t, frame, 0x10) = left_value;

    if (reported_part == 0xffffffffu || bd_rd32(self, 0x24) == 0xffffffffu) {
        FIELD(uint32_t, frame, 0x2c) = 10;
        FIELD(uint32_t, frame, 0x18) = 0;
        FIELD(uint32_t, frame, 0x1c) = 0;
        uint32_t arrow_width = bd_rd32(self, 0x44);
        FIELD(uint32_t, frame, 0x20) = arrow_width;
        FIELD(uint32_t, frame, 0x24) = arrow_width;

        uint32_t slot_source = bd_rd32(pictures, 0x50);
        uint32_t slot_vtbl = bd_rd32(slot_source, 0);
        CALL_THIS(bd_rd32(slot_vtbl, 0), slot_source, (uint32_t)(uintptr_t)(frame + 0x2c));

        uint32_t handle = FIELD(uint32_t, frame, 0x2c);
        uint32_t pictures_vtbl = bd_rd32(pictures, 0);
        CALL_THIS(bd_rd32(pictures_vtbl, 8), pictures, handle, 0xffffffffu);

        uint32_t handle2 = FIELD(uint32_t, frame, 0x2c);
        bd_wr32(bd_rd32(pictures, 0x28), handle2 * 4u, 0);

        uint32_t target_vtbl = bd_rd32(target, 0);
        FIELD(uint32_t, frame, 0x14) = target_vtbl;

        int32_t signed_value = (int32_t)left_value;
        int32_t whole = signed_value / 1000;
        int32_t fraction = signed_value % 1000;

        uint32_t image = bd_rd32(bd_rd32(pictures, 0x60), handle2 * 8u + 4u);
        CALL_THIS(bd_rd32(target_vtbl, 0x4c), target, image, (uint32_t)whole, (uint32_t)fraction,
                  (uint32_t)(uintptr_t)(frame + 0x18), 0, 0);
    }

    pictures = bd_rd32(self, 0x64);
    uint32_t right_value = bd_rd32(bd_rd32(pictures, 8), 0x5c);
    uint32_t reported_part_again = bd_rd32(self, 0x28);
    FIELD(uint32_t, frame, 0x10) = right_value;

    if (reported_part_again == 1u || bd_rd32(self, 0x24) == 1u) {
        uint32_t arrow_width = bd_rd32(self, 0x44);
        FIELD(uint32_t, frame, 0x1c) = 0;
        FIELD(uint32_t, frame, 0x18) = arrow_width;
        FIELD(uint32_t, frame, 0x24) = arrow_width;
        FIELD(uint32_t, frame, 0x2c) = 10;
        FIELD(uint32_t, frame, 0x20) = arrow_width * 2u;

        uint32_t slot_source = bd_rd32(pictures, 0x50);
        uint32_t slot_vtbl = bd_rd32(slot_source, 0);
        CALL_THIS(bd_rd32(slot_vtbl, 0), slot_source, (uint32_t)(uintptr_t)(frame + 0x2c));

        uint32_t handle = FIELD(uint32_t, frame, 0x2c);
        uint32_t pictures_vtbl = bd_rd32(pictures, 0);
        CALL_THIS(bd_rd32(pictures_vtbl, 8), pictures, handle, 0xffffffffu);

        uint32_t handle2 = FIELD(uint32_t, frame, 0x2c);
        bd_wr32(bd_rd32(pictures, 0x28), handle2 * 4u, 0);

        uint32_t target_vtbl = bd_rd32(target, 0);
        FIELD(uint32_t, frame, 0x14) = target_vtbl;

        int32_t signed_value = (int32_t)right_value;
        int32_t whole = signed_value / 1000;
        int32_t fraction = signed_value % 1000;

        uint32_t image = bd_rd32(bd_rd32(pictures, 0x60), handle2 * 8u + 4u);
        CALL_THIS(bd_rd32(target_vtbl, 0x4c), target, image, (uint32_t)whole, (uint32_t)fraction,
                  (uint32_t)(uintptr_t)(frame + 0x18), 0, 0);
    }

    pictures = bd_rd32(self, 0x64);
    uint32_t arrow_width = bd_rd32(self, 0x44);
    uint32_t knob_value = bd_rd32(bd_rd32(pictures, 8), 0x54);
    FIELD(uint32_t, frame, 0x10) = knob_value;

    uint32_t knob_width = bd_rd32(self, 0x48);
    FIELD(uint32_t, frame, 0x24) = arrow_width;
    uint32_t drag_mode = bd_rd32(self, 0x2c);
    uint32_t knob_left = arrow_width * 2u;
    FIELD(uint32_t, frame, 0x18) = knob_left;
    FIELD(uint32_t, frame, 0x1c) = 0;
    uint32_t knob_right = knob_left + knob_width;
    FIELD(uint32_t, frame, 0x20) = knob_right;

    if (drag_mode == 3u) {
        FIELD(uint32_t, frame, 0x14) = bd_rd32(self, 0x30);
    } else {
        uint32_t minimum = bd_rd32(self, 0x58);
        uint32_t range = bd_rd32(self, 0x5c) - minimum;
        uint32_t value_offset = bd_rd32(self, 0x54) - minimum;
        uint32_t travel = bd_rd32(self, 0x4c) - knob_width;
        uint32_t scaled_offset = value_offset * travel;
        uint32_t rounding = (uint32_t)((int32_t)range / 2);
        uint32_t numerator = rounding + scaled_offset;
        uint32_t knob_position = (uint32_t)((int32_t)numerator / (int32_t)range);
        FIELD(uint32_t, frame, 0x14) = knob_position;
    }

    uint32_t slot_source = bd_rd32(pictures, 0x50);
    FIELD(uint32_t, frame, 0x2c) = 10;
    uint32_t slot_vtbl = bd_rd32(slot_source, 0);
    CALL_THIS(bd_rd32(slot_vtbl, 0), slot_source, (uint32_t)(uintptr_t)(frame + 0x2c));

    uint32_t handle = FIELD(uint32_t, frame, 0x2c);
    uint32_t pictures_vtbl = bd_rd32(pictures, 0);
    CALL_THIS(bd_rd32(pictures_vtbl, 8), pictures, handle, 0xffffffffu);

    uint32_t handle2 = FIELD(uint32_t, frame, 0x2c);
    uint32_t final_value = FIELD(uint32_t, frame, 0x10);
    bd_wr32(bd_rd32(pictures, 0x28), handle2 * 4u, 0);

    uint32_t target_vtbl = bd_rd32(target, 0);
    int32_t signed_value = (int32_t)final_value;
    int32_t whole = signed_value / 1000;
    int32_t fraction = signed_value % 1000;

    uint32_t fresh_arrow_width = bd_rd32(self, 0x44);
    uint32_t knob_position = FIELD(uint32_t, frame, 0x14);
    uint32_t position_value = (uint32_t)whole + fresh_arrow_width + knob_position;
    uint32_t image = bd_rd32(bd_rd32(pictures, 0x60), handle2 * 8u + 4u);

    CALL_THIS(bd_rd32(target_vtbl, 0x4c), target, image, position_value, (uint32_t)fraction,
              (uint32_t)(uintptr_t)(frame + 0x18), 0, 0);

    return 0;
}
