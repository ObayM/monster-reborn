#include "../decomp.h"

static uint32_t VFunc(void *object, uint32_t offset) {
    uint8_t *vtable = *(uint8_t **)object;
    return *(uint32_t *)(vtable + offset);
}

static uint32_t VFuncAt(void *vtable, uint32_t offset) {
    return *(uint32_t *)((uint8_t *)vtable + offset);
}

/* C does not define right shifts of negative numbers, so spell out the arithmetic shift. */
static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t bits = (uint32_t)value;
    if (value < 0) {
        return (int32_t)~((~bits) >> shift);
    }
    return (int32_t)(bits >> shift);
}

/* Division by two and 256, rounded towards zero like the original code. */
static int32_t Div2Trunc(int32_t value) {
    uint32_t bits = (uint32_t)value;
    if (value < 0) {
        bits += 1u;
    }
    return Sar32((int32_t)bits, 1);
}

static int32_t Div256Trunc(int32_t value) {
    uint32_t bits = (uint32_t)value;
    if (value < 0) {
        bits += 255u;
    }
    return Sar32((int32_t)bits, 8);
}

/* Draws the match board and its result display. */
GAME_FN(0x444870, THISCALL, void, Match_DrawBoard, (uint8_t *self, void *renderer, int32_t progress, int32_t alpha)) {
    int32_t sprite_height = (int32_t)ORIG_STACK(uint32_t, 0x14);
    int32_t sprite_width = (int32_t)ORIG_STACK(uint32_t, 0x1c);
    int32_t center_x = 400;
    int32_t center_y = 300;
    int32_t y_shift = 0;

    void *sprite = (void *)CALL(ImageList_Get, self + 0x1c, 0);
    CALL_THIS(VFunc(sprite, 0x38), sprite, &sprite_width, &sprite_height);

    if (progress == 0) {
        uint32_t offset = (256u - (uint32_t)alpha) * (uint32_t)sprite_height;
        offset = 0u - offset;
        offset <<= 1;
        y_shift = Sar32((int32_t)offset, 8);
    } else if (progress > 0x80) {
        y_shift = progress - 0x80;
    } else if (progress >= 0x40) {
        center_x = (int32_t)(CALL(Random_Next, (void *)ADDR(Rand_Twister)) % 17u + 0x188u);
        center_y = (int32_t)(CALL(Random_Next, (void *)ADDR(Rand_Twister)) % 17u + 0x124u);
    }

    uint8_t *state = *(uint8_t **)(self + 0x24);
    int32_t packed_pos1 = *(int32_t *)(state + 0x4c);
    int32_t slot1 = 9;
    void *slot_manager = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(slot_manager, 0), slot_manager, &slot1);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, (uint32_t)slot1, 0xffffffffu);

    uint8_t *flag_slots = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(flag_slots + (uint32_t)slot1 * 4u) = 0;

    int32_t half_y_shift = Div2Trunc(y_shift);

    int32_t y1 = -Div2Trunc(sprite_height);
    y1 -= (packed_pos1 % 1000);
    y1 += half_y_shift;
    y1 += center_y;

    int32_t x1 = (packed_pos1 / 1000) - Div2Trunc(sprite_width);
    x1 += center_x;

    void *renderer_vtable1 = *(void **)renderer;
    uint8_t *records = *(uint8_t **)(self + 0x7c);
    void *record1 = *(void **)(records + (uint32_t)slot1 * 8u + 4u);
    CALL_THIS(VFuncAt(renderer_vtable1, 0x48), renderer, record1, x1, y1, alpha, 0, 0, 0);

    state = *(uint8_t **)(self + 0x24);
    int32_t packed_pos2 = *(int32_t *)(state + 0x54);
    int32_t slot2 = 10;
    slot_manager = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(slot_manager, 0), slot_manager, &slot2);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, (uint32_t)slot2, 0xffffffffu);

    flag_slots = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(flag_slots + (uint32_t)slot2 * 4u) = 0;

    void *renderer_vtable2 = *(void **)renderer;

    int32_t y2 = -Div2Trunc(sprite_height);
    y2 -= (packed_pos2 % 1000);
    y2 += half_y_shift;
    y2 += center_y;

    int32_t x2 = (packed_pos2 / 1000) - Div2Trunc(sprite_width);
    x2 += center_x;

    records = *(uint8_t **)(self + 0x7c);
    void *record2 = *(void **)(records + (uint32_t)slot2 * 8u + 4u);
    CALL_THIS(VFuncAt(renderer_vtable2, 0x48), renderer, record2, x2, y2, alpha, 0, 0, 0);

    int32_t slot3 = 0;
    slot_manager = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(slot_manager, 0), slot_manager, &slot3);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, (uint32_t)slot3, 0xffffffffu);

    flag_slots = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(flag_slots + (uint32_t)slot3 * 4u) = 0;

    records = *(uint8_t **)(self + 0x7c);
    void *record3 = *(void **)(records + (uint32_t)slot3 * 8u + 4u);
    void *renderer_vtable3 = *(void **)renderer;
    int32_t y3 = center_y + half_y_shift;
    CALL_THIS(VFuncAt(renderer_vtable3, 0x50), renderer, record3, center_x, y3, 0, alpha);

    if (progress == 0) {
        return;
    }

    uint32_t result = Match_Result;
    uint32_t result_slot = result + 5u;

    uint32_t slot4 = result_slot;
    slot_manager = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(slot_manager, 0), slot_manager, &slot4);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, slot4, 0xffffffffu);

    flag_slots = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(flag_slots + slot4 * 4u) = 0;

    records = *(uint8_t **)(self + 0x7c);
    void *record4 = *(void **)(records + slot4 * 8u + 4u);

    int32_t plate_width = (int32_t)ORIG_STACK(uint32_t, 0x28);
    int32_t plate_height = (int32_t)ORIG_STACK(uint32_t, 0x2c);
    CALL_THIS(VFunc(record4, 0x38), record4, &plate_width, &plate_height);

    uint32_t factor;
    if (progress < 0x40) {
        uint32_t angle = (((uint32_t)progress << 1) - 0x80u) & 0x1ffu;
        int32_t cosine = *(int32_t *)(ADDR(Math_Cosines) + angle * 4u);
        factor = 0x180u - (uint32_t)Sar32(cosine, 9);
    } else {
        factor = 0x100u;
    }

    uint32_t slot5 = result_slot;
    int32_t scaled[2] = { Div256Trunc((int32_t)(factor * (uint32_t)plate_width)),
                          Div256Trunc((int32_t)(factor * (uint32_t)plate_height)) };

    slot_manager = *(void **)(self + 0x6c);
    CALL_THIS(VFunc(slot_manager, 0), slot_manager, &slot5);
    CALL_THIS(VFunc(self + 0x1c, 8), self + 0x1c, slot5, 0xffffffffu);

    flag_slots = *(uint8_t **)(self + 0x44);
    *(uint32_t *)(flag_slots + slot5 * 4u) = 0;

    int32_t final_y = 300 - Div2Trunc(scaled[1]);
    final_y -= y_shift;
    int32_t final_x = 400 - Div2Trunc(scaled[0]);

    records = *(uint8_t **)(self + 0x7c);
    void *record5 = *(void **)(records + slot5 * 8u + 4u);
    void *renderer_vtable4 = *(void **)renderer;
    CALL_THIS(VFuncAt(renderer_vtable4, 0x48), renderer, record5, final_x, final_y, alpha, 0, scaled, 0);
}
