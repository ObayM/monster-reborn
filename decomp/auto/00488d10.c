#include "../pictures.h"

/* UI helper: computes a position from a selector (2/3, 8, 4) and calls PointerGlide_StartIfKeysUsed */
GAME_FN(0x488d10, THISCALL, uint32_t, TitleScreen_MoveCursorToItem,
        (uint8_t *self, int32_t selector, int32_t item)) {
    /* the virtual calls below are handed pointers to these slots and write their results back into them */
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *scratch_slot = (int32_t *)(frame + 0x08);
    int32_t *selector_slot = (int32_t *)(frame + 0x10);
    int32_t *item_slot = (int32_t *)(frame + 0x14);
    uint32_t pointer = Pointer_Object;
    int32_t page;

    *scratch_slot = (int32_t)(uintptr_t)self;
    *selector_slot = selector;
    *item_slot = item;

    page = *selector_slot;

    if (page == 2 || page == 3) {
        uint8_t *positions;
        int32_t index;
        int32_t spot;
        uint32_t picture;
        uint8_t *vt;
        int32_t step;
        int32_t chosen;
        int32_t remainder;
        uint32_t product;

        positions = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
        index = (page == 2) ? 7 : 14;
        spot = FIELD(int32_t, positions, (uint32_t)index * 8u + 0xcu);
        picture = CALL(ImageList_Get, self + 0x24, (uint32_t)(index + 1));
        vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)picture, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), (uint8_t *)(uintptr_t)picture, scratch_slot, selector_slot);
        step = (*selector_slot) / 5;
        *selector_slot = step;
        chosen = *item_slot;
        remainder = spot % 1000;
        product = ((uint32_t)chosen + 1u) * (uint32_t)step;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, (uint32_t)remainder, 400u,
                         product + (uint32_t)remainder - 1u);
    }

    if (page == 8) {
        uint8_t *positions;
        int32_t item_value;

        positions = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xb8);
        item_value = *item_slot;
        if (item_value >= 2) {
            uint32_t index;
            int32_t spot;
            uint32_t picture;
            uint8_t *vt;
            int32_t width, height;
            uint32_t x, y, edx_arg;

            index = (uint32_t)item_value - 1u;
            spot = FIELD(int32_t, positions, index * 8u + 4u);
            picture = CALL(ImageList_Get, self + 0xb0, index);
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)picture, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x38), (uint8_t *)(uintptr_t)picture, item_slot, selector_slot);
            width = *item_slot;
            height = *selector_slot;
            x = (uint32_t)(spot / 1000) + (uint32_t)(width / 2);
            y = (uint32_t)(spot % 1000) + (uint32_t)(height / 2);
            edx_arg = (height < 0) ? 0xffffffffu : 0u;
            return CALL(PointerGlide_StartIfKeysUsed, pointer, edx_arg, x, y);
        } else {
            int32_t base;
            int32_t anchor, picked;
            uint32_t x, y, edx_arg;

            base = GAME_VAR(int32_t, 0x5dbda0);
            anchor = FIELD(int32_t, positions, (uint32_t)base * 8u + 0x14u);
            picked = FIELD(int32_t, positions, ((uint32_t)item_value + (uint32_t)base) * 8u + 4u);
            x = (uint32_t)(picked / 1000) + (uint32_t)((anchor / 1000) / 2);
            y = (uint32_t)((anchor % 1000) / 2) + (uint32_t)(picked % 1000);
            edx_arg = (uint32_t)(picked % 1000);
            return CALL(PointerGlide_StartIfKeysUsed, pointer, edx_arg, x, y);
        }
    }

    if (page == 4) {
        int32_t item_value;
        item_value = *item_slot;
        if (item_value < 0) {
            return (uint32_t)item_value;
        } else {
            uint8_t *positions;
            uint32_t index;
            int32_t spot;
            uint32_t ref_object, surface, method;
            uint8_t *vt;
            int32_t picture_index, mark_index, image_index;
            uint8_t *marks;
            int32_t width, height;
            uint32_t x, y, edx_arg;

            positions = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x2c);
            index = (uint32_t)item_value + 0x23u;
            *item_slot = (int32_t)index;
            spot = FIELD(int32_t, positions, index * 8u + 4u) + FIELD(int32_t, positions, 0x114u);

            ref_object = FIELD(uint32_t, self, 0x74);
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)ref_object, 0);
            method = FIELD(uint32_t, vt, 0);
            CALL_THIS(method, (uint8_t *)(uintptr_t)ref_object, item_slot);

            picture_index = *item_slot;
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, self + 0x24, 0);
            method = FIELD(uint32_t, vt, 8);
            CALL_THIS(method, self + 0x24, (uint32_t)picture_index, 0xffffffffu);

            marks = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x4c);
            mark_index = *item_slot;
            FIELD(uint32_t, marks, (uint32_t)mark_index * 4u) = 0;

            image_index = *item_slot;
            surface = FIELD(uint32_t,
                            (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x84),
                            (uint32_t)image_index * 8u + 4u);
            vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)(uintptr_t)surface, 0);
            method = FIELD(uint32_t, vt, 0x38);
            CALL_THIS(method, (uint8_t *)(uintptr_t)surface, selector_slot, scratch_slot);

            width = *selector_slot;
            height = *scratch_slot;
            x = (uint32_t)(spot / 1000) + (uint32_t)(width / 2);
            y = (uint32_t)(spot % 1000) + (uint32_t)(height / 2);
            edx_arg = (height < 0) ? 0xffffffffu : 0u;
            return CALL(PointerGlide_StartIfKeysUsed, pointer, edx_arg, x, y);
        }
    }

    return (uint32_t)page;
}
