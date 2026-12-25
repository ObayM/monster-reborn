#include "../decomp.h"

/* Draws one of the six disabled-card slots, turned or straight, centred on its place */
GAME_FN(0x4531c0, THISCALL, uint32_t, DisableEffect_Draw, (uint8_t *self, uint32_t ctx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index_out = (uint32_t *)(frame + 0x10);
    uint32_t *height_out = (uint32_t *)(frame + 0x14);
    uint32_t *width_out = (uint32_t *)(frame + 0x18);

    uint16_t flags = FIELD(uint16_t, self, 0x14);
    uint64_t screen = CALL64(Place_GetScreenPos,
                             (uint32_t)(flags & 1),
                             (uint32_t)((flags >> 1) & 0x1f),
                             (uint32_t)((flags >> 6) & 0xff));
    uint32_t center_x = (uint32_t)screen;
    uint32_t center_y = (uint32_t)(screen >> 32);

    int32_t pos = FIELD(int32_t, self, 0x10);
    uint32_t slot = (uint32_t)((pos / 2) % 6);

    uint32_t counter = FIELD(uint32_t, self, 0x68);
    *index_out = slot;
    uint32_t counter_vtbl = *(uint32_t *)(uintptr_t)counter;
    CALL_THIS(*(uint32_t *)(uintptr_t)counter_vtbl, (void *)(uintptr_t)counter, index_out);

    uint32_t index = *index_out;
    uint32_t list = (uint32_t)(uintptr_t)(self + 0x18);
    uint32_t list_vtbl = *(uint32_t *)(uintptr_t)list;
    CALL_THIS(*(uint32_t *)(uintptr_t)(list_vtbl + 8), (void *)(uintptr_t)list, index, 0xffffffffu);

    uint32_t array_base = FIELD(uint32_t, self, 0x40);
    uint32_t array_index = *index_out;
    *(uint32_t *)(uintptr_t)(array_base + array_index * 4u) = 0;

    uint32_t entries_base = FIELD(uint32_t, self, 0x78);
    uint32_t entry_index = *index_out;
    uint32_t card = *(uint32_t *)(uintptr_t)(entries_base + entry_index * 8u + 4u);

    uint32_t card_vtbl = *(uint32_t *)(uintptr_t)card;
    CALL_THIS(*(uint32_t *)(uintptr_t)(card_vtbl + 0x38),
              (void *)(uintptr_t)card, width_out, height_out);

    if (FIELD(uint8_t, self, 0x15) & 0x40) {
        int32_t width = (int32_t)*width_out;
        int32_t height = (int32_t)*height_out;
        uint32_t x = center_x - (uint32_t)(height / 2);
        uint32_t y = center_y - (uint32_t)(width / 2);
        return CALL(Sprite_DrawTurned, ctx, card, x, y, 0x5a, 0x10000);
    } else {
        int32_t height = (int32_t)*height_out;
        int32_t width = (int32_t)*width_out;
        uint32_t x = center_x - (uint32_t)(width / 2);
        uint32_t y = center_y - (uint32_t)(height / 2);
        uint32_t ctx_vtbl = *(uint32_t *)(uintptr_t)ctx;
        return CALL_THIS(*(uint32_t *)(uintptr_t)(ctx_vtbl + 0x4c),
                         (void *)(uintptr_t)ctx,
                         (void *)(uintptr_t)card,
                         x, y, 0u, 0u, 0u);
    }
}
