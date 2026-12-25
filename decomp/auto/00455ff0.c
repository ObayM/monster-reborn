#include "../decomp.h"

static int32_t sar8(int32_t value) {
    return (int32_t)(((uint32_t)value >> 8) | ((value < 0) ? 0xff000000u : 0u));
}

/* resets two label entries and draws the second picture at the first one's position, turned by the counter */
GAME_FN(0x455ff0, THISCALL, uint32_t, SpinLabel_Draw, (uint32_t self, uint32_t param)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t label = self + 0x14;
    uint32_t index;
    uint32_t object;
    uint32_t vtable;
    uint32_t counter;
    int32_t angle;

    *(uint32_t *)(frame + 0xc) = 0;
    *(uint32_t *)(self + 0x10) = (*(uint32_t *)(self + 0x10) + 4) & 0xff;

    object = *(uint32_t *)(label + 0x50);
    vtable = *(uint32_t *)object;
    CALL_THIS(*(uint32_t *)vtable, object, (uint32_t)(frame + 0xc));

    index = *(uint32_t *)(frame + 0xc);
    vtable = *(uint32_t *)label;
    CALL_THIS(*(uint32_t *)(vtable + 8), label, index, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(label + 0x28) + index * 4) = 0;

    object = *(uint32_t *)(*(uint32_t *)(label + 0x60) + index * 8 + 4);
    vtable = *(uint32_t *)object;
    CALL_THIS(*(uint32_t *)(vtable + 0x38), object,
              (uint32_t)(frame + 0x14), (uint32_t)(frame + 0x10));

    counter = *(uint32_t *)(self + 0x10);
    angle = 0x100;
    if (counter < 0x40) {
        uint32_t entry = (counter + counter - 0x80u) & 0x1ffu;
        angle = sar8(*(int32_t *)(ADDR(Math_Cosines) + entry * 4));
    } else if (counter > 0xc0) {
        uint32_t entry = (counter + counter + 0x80u) & 0x1ffu;
        angle = sar8(*(int32_t *)(ADDR(Math_Cosines) + entry * 4));
    }

    *(uint32_t *)(frame + 0xc) = 0;

    object = *(uint32_t *)(label + 0x50);
    vtable = *(uint32_t *)object;
    CALL_THIS(*(uint32_t *)vtable, object, (uint32_t)(frame + 0xc));

    index = *(uint32_t *)(frame + 0xc);
    vtable = *(uint32_t *)label;
    CALL_THIS(*(uint32_t *)(vtable + 8), label, index, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(label + 0x28) + index * 4) = 0;

    object = *(uint32_t *)(*(uint32_t *)(label + 0x60) + index * 8 + 4);
    vtable = *(uint32_t *)param;
    return CALL_THIS(*(uint32_t *)(vtable + 0x48), param, object,
                     0x314u - *(uint32_t *)(frame + 0x14),
                     0x24cu - *(uint32_t *)(frame + 0x10),
                     (uint32_t)angle, 0u, 0u, 0u);
}
