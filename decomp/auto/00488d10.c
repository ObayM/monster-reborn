#include "../pictures.h"
#include "../types/screen.h"

/* UI helper: computes a position from a selector (2/3, 8, 4) and calls PointerGlide_StartIfKeysUsed */
GAME_FN(0x488d10, THISCALL, uint32_t, TitleScreen_MoveCursorToItem,
        (TitleScreen *self, int32_t selector, int32_t item)) {
    /* the virtual calls below are handed pointers to these slots and write their results back into them */
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *scratch_slot = (int32_t *)(frame + 0x08);
    int32_t *selector_slot = (int32_t *)(frame + 0x10);
    int32_t *item_slot = (int32_t *)(frame + 0x14);
    uint32_t pointer = Pointer_Object;

    *scratch_slot = (int32_t)(uintptr_t)self;
    *selector_slot = selector;
    *item_slot = item;
    int32_t page = *selector_slot;

    if (page == 2 || page == 3) {
        int32_t *positions = (int32_t *)(uintptr_t)self->pictures.list.names;
        int32_t index = (page == 2) ? 7 : 14;
        int32_t spot = positions[2 * index + 3];
        Surface *picture = (Surface *)CALL(ImageList_Get, &self->pictures.list, index + 1);
        VCALL(picture, SURFACE_GET_SIZE, scratch_slot, selector_slot);
        int32_t step = *selector_slot / 5;
        *selector_slot = step;
        uint32_t product = ((uint32_t)*item_slot + 1u) * (uint32_t)step;
        int32_t spot_y = spot % 1000;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, (uint32_t)spot_y, 400u,
                    product + (uint32_t)spot_y - 1u);
    }

    if (page == 8) {
        int32_t *positions = (int32_t *)(uintptr_t)self->options.list.names;
        int32_t item_value = *item_slot;
        if (item_value >= 2) {
            uint32_t index = (uint32_t)item_value - 1u;
            int32_t spot = positions[2 * index + 1];
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->options.list, index);
            VCALL(picture, SURFACE_GET_SIZE, item_slot, selector_slot);
            int32_t width = *item_slot;
            int32_t height = *selector_slot;
            uint32_t x = (uint32_t)(spot / 1000) + (uint32_t)(width / 2);
            uint32_t y = (uint32_t)(spot % 1000) + (uint32_t)(height / 2);
            uint32_t edx_arg = (height < 0) ? 0xffffffffu : 0u;
            return CALL(PointerGlide_StartIfKeysUsed, pointer, edx_arg, x, y);
        }
        int32_t base = TitleScreen_MenuBaseIndex;
        int32_t anchor = positions[2 * base + 5];
        int32_t picked = positions[2 * ((uint32_t)item_value + (uint32_t)base) + 1];
        uint32_t x = (uint32_t)(picked / 1000) + (uint32_t)((anchor / 1000) / 2);
        uint32_t y = (uint32_t)((anchor % 1000) / 2) + (uint32_t)(picked % 1000);
        return CALL(PointerGlide_StartIfKeysUsed, pointer, (uint32_t)(picked % 1000), x, y);
    }

    if (page == 4) {
        int32_t item_value = *item_slot;
        if (item_value < 0)
            return (uint32_t)item_value;

        int32_t *positions = (int32_t *)(uintptr_t)self->pictures.list.names;
        uint32_t index = (uint32_t)item_value + 0x23u;
        *item_slot = (int32_t)index;
        int32_t spot = positions[2 * index + 1] + FIELD(int32_t, positions, 0x114);

        void *chooser = (void *)(uintptr_t)self->pictures.list.ref.obj;
        VCALL(chooser, 0, item_slot);

        int32_t picture_index = *item_slot;
        VCALL(&self->pictures, 8, (uint32_t)picture_index, 0xffffffffu);

        uint32_t *marks = FIELD(uint32_t *, &self->pictures.list, 0x28);
        marks[*item_slot] = 0;

        OwnedPtr *images = (OwnedPtr *)(uintptr_t)self->pictures.list.images.first;
        Surface *picture = (Surface *)images[*item_slot].ptr;
        VCALL(picture, SURFACE_GET_SIZE, selector_slot, scratch_slot);

        int32_t width = *selector_slot;
        int32_t height = *scratch_slot;
        uint32_t x = (uint32_t)(spot / 1000) + (uint32_t)(width / 2);
        uint32_t y = (uint32_t)(spot % 1000) + (uint32_t)(height / 2);
        uint32_t edx_arg = (height < 0) ? 0xffffffffu : 0u;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, edx_arg, x, y);
    }

    return (uint32_t)page;
}
