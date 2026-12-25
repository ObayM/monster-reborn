#include "../pictures.h"

/* Draws one of the pictures in the slots around the balance panels. */
static void DrawBalanceSlot(uint8_t *self, uint32_t target, uint32_t *selected,
                            uint32_t picture, uint32_t target_slot, uint32_t x, uint32_t y)
{
    uint32_t selector = FIELD(uint32_t, self, 0x60);
    *selected = picture;
    uint32_t selector_vtbl = FIELD(uint32_t, (void *)(uintptr_t)selector, 0);
    uint32_t select_fn = FIELD(uint32_t, (void *)(uintptr_t)selector_vtbl, 0);
    CALL_THIS(select_fn, (void *)(uintptr_t)selector, selected);

    uint32_t index = *selected;
    uint32_t pictures_vtbl = FIELD(uint32_t, self, 0x10);
    uint32_t select_picture_fn = FIELD(uint32_t, (void *)(uintptr_t)pictures_vtbl, 0x8);
    CALL_THIS(select_picture_fn, (void *)(self + 0x10), index, 0xffffffffu);

    uint32_t counts = FIELD(uint32_t, self, 0x38);
    uint32_t count_index = *selected;
    FIELD(uint32_t, (void *)(uintptr_t)counts, count_index * 4) = 0;

    uint32_t values = FIELD(uint32_t, self, 0x70);
    uint32_t value_index = *selected;
    uint32_t value = FIELD(uint32_t, (void *)(uintptr_t)values, value_index * 8 + 4);
    uint32_t target_vtbl = FIELD(uint32_t, (void *)(uintptr_t)target, 0);
    uint32_t draw_fn = FIELD(uint32_t, (void *)(uintptr_t)target_vtbl, target_slot);
    CALL_THIS(draw_fn, (void *)(uintptr_t)target, value, x, y, 0u, 0u, 0u);
}

/* Draws the sliding balance panels, their four slots and the balance number. */
GAME_FN(0x476e80, THISCALL, uint32_t, SideBalance_Draw, (uint8_t *self, uint32_t target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *selected_slot = (uint32_t *)(frame + 0x18);

    int32_t balance = FIELD(int32_t, self, 0x9c);
    uint32_t picture;
    if (balance > 0) picture = 2;
    else if (balance < 0) picture = 4;
    else picture = 3;

    uint32_t panel = CALL(ImageList_Get, (void *)(self + 0x10), picture);
    uint32_t panel_vtbl = FIELD(uint32_t, (void *)(uintptr_t)panel, 0);
    uint32_t get_size_fn = FIELD(uint32_t, (void *)(uintptr_t)panel_vtbl, 0x38);
    CALL_THIS(get_size_fn, (void *)(uintptr_t)panel, (void *)(frame + 0xc), (void *)(frame + 0x10));

    uint32_t panel0_vtbl = FIELD(uint32_t, self, 0xa8);
    uint32_t set_key0_fn = FIELD(uint32_t, (void *)(uintptr_t)panel0_vtbl, 0x64);
    CALL_THIS(set_key0_fn, (void *)(self + 0xa8), 0u, 0u);

    uint32_t panel1_vtbl = FIELD(uint32_t, self, 0x128);
    uint32_t set_key1_fn = FIELD(uint32_t, (void *)(uintptr_t)panel1_vtbl, 0x64);
    CALL_THIS(set_key1_fn, (void *)(self + 0x128), 0u, 0u);

    if (FIELD(uint32_t, self, 0xa0) != 0) {
        int32_t angle_time = (int32_t)((uint32_t)FIELD(uint32_t, self, 0xa4) << 7);
        int32_t angle = angle_time / 10;
        if (angle >= 0x80) angle = 0x80;
        int32_t width = FIELD(int32_t, frame, 0xc);
        uint32_t cosine_index = ((uint32_t)(angle - 0x80)) & 0x1ff;
        int32_t cosine = *(const int32_t *)(uintptr_t)(ADDR(Math_Cosines) + cosine_index * 4u);
        int32_t product = (int32_t)((uint32_t)cosine * (uint32_t)width);
        int32_t shifted = product >> 16;
        int32_t y = shifted - width + 0x320;
        uint32_t x = (uint32_t)(uintptr_t)(self + 0xa8) + ((uint32_t)FIELD(uint32_t, self, 0x22c) << 7);
        uint32_t target_vtbl = FIELD(uint32_t, (void *)(uintptr_t)target, 0);
        uint32_t draw_fn = FIELD(uint32_t, (void *)(uintptr_t)target_vtbl, 0x8);
        CALL_THIS(draw_fn, (void *)(uintptr_t)target, x, y, 0x127u, 0u, 0u, 0u);
    }

    if (FIELD(uint32_t, self, 0x9c) != 0) {
        int32_t elapsed = (int32_t)FIELD(uint32_t, self, 0xa4) - 0xf;
        int32_t positive_elapsed = (elapsed > 0) ? elapsed : 0;
        int32_t angle_time = (int32_t)((uint32_t)positive_elapsed << 7);
        int32_t angle = angle_time / 10;
        if (angle >= 0x80) angle = 0x80;
        int32_t width = FIELD(int32_t, frame, 0xc);
        uint32_t cosine_index = ((uint32_t)(angle - 0x80)) & 0x1ff;
        int32_t cosine = *(const int32_t *)(uintptr_t)(ADDR(Math_Cosines) + cosine_index * 4u);
        int32_t product = (int32_t)((uint32_t)cosine * (uint32_t)width);
        int32_t shifted = product >> 16;
        int32_t y = 0x320 - shifted;
        uint32_t x = (uint32_t)(uintptr_t)(self + 0xa8) + ((uint32_t)FIELD(uint32_t, self, 0x228) << 7);
        uint32_t target_vtbl = FIELD(uint32_t, (void *)(uintptr_t)target, 0);
        uint32_t draw_fn = FIELD(uint32_t, (void *)(uintptr_t)target_vtbl, 0x8);
        CALL_THIS(draw_fn, (void *)(uintptr_t)target, x, y, 0x127u, 0u, 0u, 0u);
    }

    DrawBalanceSlot(self, target, selected_slot, 9, 0x4c, 0x2ea, 0x139);
    DrawBalanceSlot(self, target, selected_slot, 0xa, 0x4c, 0x2b0, 0x13e);
    DrawBalanceSlot(self, target, selected_slot, 0xb, 0x4c, 0x2b0, 0x1e0);
    DrawBalanceSlot(self, target, selected_slot, 8, 0x8, 0x2e7, 0x13e);

    if (FIELD(uint32_t, self, 0x9c) != 0) {
        FIELD(uint32_t, self, 0x2d0) = 0x2f5;
        FIELD(uint32_t, self, 0x2d4) = 0x153;
        uint32_t number_vtbl = FIELD(uint32_t, self, 0x230);
        uint32_t draw_number_fn = FIELD(uint32_t, (void *)(uintptr_t)number_vtbl, 0xc);
        CALL_THIS(draw_number_fn, (void *)(self + 0x230), target);
    }

    uint32_t time = FIELD(uint32_t, self, 0xa4);
    if (time != 0x100) {
        time++;
        FIELD(uint32_t, self, 0xa4) = time;
    }
    return time;
}
