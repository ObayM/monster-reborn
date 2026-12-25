#include "../types/std.h"

/* Draws one of the six disabled-card slots, turned or straight, centred on its place */
typedef struct DisableCounter { uint32_t vtbl; } DisableCounter;
typedef struct DisableEntry { uint32_t pad; void *card; } DisableEntry;

typedef struct DisableSlot {
    uint8_t pad[0x10];
    int32_t slot_pos;                /* 0x10 */
    uint16_t place;                  /* 0x14  bit 0 player, bits 1-5 place, bits 6-13 card, bit 14 turned */
    uint8_t pad2[2];
    struct { uint32_t vtbl; } list;  /* 0x18 */
    uint8_t pad3[0x40 - 0x1c];
    uint32_t *drawn;                 /* 0x40 */
    uint8_t pad4[0x68 - 0x44];
    DisableCounter *counter;         /* 0x68 */
    uint8_t pad5[0x78 - 0x6c];
    DisableEntry *entries;           /* 0x78 */
} DisableSlot;

GAME_FN(0x4531c0, THISCALL, uint32_t, DisableEffect_Draw, (DisableSlot *self, void *ctx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index_out = (uint32_t *)(frame + 0x10);
    uint32_t *height_out = (uint32_t *)(frame + 0x14);
    uint32_t *width_out = (uint32_t *)(frame + 0x18);

    uint16_t flags = self->place;
    uint64_t screen = CALL64(Place_GetScreenPos,
                             (uint32_t)(flags & 1),
                             (uint32_t)((flags >> 1) & 0x1f),
                             (int32_t)((flags >> 6) & 0xff));
    uint32_t center_x = (uint32_t)screen;
    uint32_t center_y = (uint32_t)(screen >> 32);

    uint32_t slot = (uint32_t)((self->slot_pos / 2) % 6);

    DisableCounter *counter = self->counter;
    *index_out = slot;
    VCALL(counter, 0, index_out);

    uint32_t index = *index_out;
    VCALL(&self->list, 8, index, 0xffffffffu);

    uint32_t *drawn = self->drawn;
    index = *index_out;
    drawn[index] = 0;

    DisableEntry *entries = self->entries;
    index = *index_out;
    void *card = entries[index].card;
    VCALL(card, 0x38, width_out, height_out);

    if (self->place & 0x4000) {
        int32_t width = (int32_t)*width_out;
        int32_t height = (int32_t)*height_out;
        uint32_t x = center_x - (uint32_t)(height / 2);
        uint32_t y = center_y - (uint32_t)(width / 2);
        return CALL(Sprite_DrawTurned, ctx, card, x, y, 0x5a, 0x10000);
    }
    int32_t height = (int32_t)*height_out;
    int32_t width = (int32_t)*width_out;
    uint32_t x = center_x - (uint32_t)(width / 2);
    uint32_t y = center_y - (uint32_t)(height / 2);
    return VCALL(ctx, 0x4c, card, x, y, 0, 0, 0);
}
