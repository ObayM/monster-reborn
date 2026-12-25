#include "../pictures.h"

static uint32_t Sar16(uint32_t value)
{
    return (value >> 16) | ((value & 0x80000000u) ? 0xffff0000u : 0u);
}

/* Advances the label's slide and draws its picture once the slide passes the threshold. */
GAME_FN(0x456360, THISCALL, uint32_t, LayerLabel_Draw, (uint8_t *self, uint8_t *canvas))
{
    volatile uint32_t slot8;
    volatile uint32_t slot0c = ORIG_STACK(uint32_t, 0x0c);
    volatile uint32_t slot10 = ORIG_STACK(uint32_t, 0x10);
    uint32_t show_label;
    uint32_t progress;
    uint32_t angle;
    uint32_t picture_index;
    uint32_t cosine;
    uint32_t cosine_index;
    uint32_t base_y;
    uint32_t angle_offset;
    uint32_t picture_address;
    uint32_t draw_y;
    uint32_t draw_x;
    uint32_t scaled_height;
    int32_t half_angle;
    int32_t half_height;
    uint8_t *picture_source;
    uint8_t *picture_owner;
    uint8_t *entries;
    uint8_t *picture;
    uint8_t *self_object;
    uint32_t *ages;
    uint32_t *vtable;
    uint32_t *picture_vtable;

    show_label = 0;
    if (CALL(Net_IsWaiting) != 0) {
        if (CALL(DuelField_IsBusy) == 0) {
            show_label = 1;
        }
    }
    FIELD(uint32_t, self, 0x10) = show_label;

    progress = FIELD(uint32_t, self, 0x14);
    if (show_label != 0) {
        if ((int32_t)progress < 0x100) {
            progress += 4u;
            FIELD(uint32_t, self, 0x14) = progress;
        }
    } else {
        if ((int32_t)progress > 0) {
            progress -= 4u;
            FIELD(uint32_t, self, 0x14) = progress;
        }
    }

    progress = FIELD(uint32_t, self, 0x14);
    if ((int32_t)progress <= 0x0e0) {
        return progress;
    }

    angle = progress * 8u - 0x700u;
    picture_source = FIELD(uint8_t *, self, 0x68);
    picture_owner = self + 0x18;

    slot8 = 1u;
    vtable = *(uint32_t **)picture_source;
    CALL_THIS(vtable[0], picture_source, (uint32_t)&slot8);

    picture_index = slot8;
    vtable = *(uint32_t **)picture_owner;
    CALL_THIS(vtable[2], picture_owner, picture_index, 0xffffffffu);

    ages = FIELD(uint32_t *, self, 0x40);
    ages[picture_index] = 0u;

    entries = FIELD(uint8_t *, self, 0x78);
    picture = *(uint8_t **)(entries + picture_index * 8u + 4u);
    picture_vtable = *(uint32_t **)picture;
    CALL_THIS(picture_vtable[0x0e], picture, (uint32_t)&slot10, (uint32_t)&slot0c);

    picture_source = FIELD(uint8_t *, self, 0x68);
    half_angle = (int32_t)angle / 2;
    angle_offset = (uint32_t)half_angle - 0x80u;
    base_y = GAME_VAR(uint32_t, 0x005db570);

    slot8 = 1u;
    cosine_index = angle_offset & 0x1ffu;
    cosine = (&GAME_VAR(uint32_t, ADDR(Math_Cosines)))[cosine_index];

    vtable = *(uint32_t **)picture_source;
    CALL_THIS(vtable[0], picture_source, (uint32_t)&slot8);

    picture_index = slot8;
    vtable = *(uint32_t **)picture_owner;
    CALL_THIS(vtable[2], picture_owner, picture_index, 0xffffffffu);

    ages = FIELD(uint32_t *, self, 0x40);
    ages[picture_index] = 0u;

    half_height = (int32_t)(uint32_t)slot10 / 2;
    draw_y = base_y - (uint32_t)half_height;

    scaled_height = ((uint32_t)slot0c + 0x10u) * cosine;
    draw_x = Sar16(scaled_height) - (uint32_t)slot0c;

    entries = FIELD(uint8_t *, self, 0x78);
    picture_address = *(uint32_t *)(entries + picture_index * 8u + 4u);
    self_object = *(uint8_t **)self;
    vtable = *(uint32_t **)canvas;

    return CALL_THIS(vtable[0x13], canvas, (uint8_t *)picture_address, draw_y, draw_x, 0u, 0u, 0u);
}
