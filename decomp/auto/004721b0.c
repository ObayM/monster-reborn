#include "../decomp.h"

/* draws/places something using the item at the slot selected by this->+0x60 */
GAME_FN(0x4721b0, THISCALL, uint32_t, sub_4721b0_4721b0, (uint8_t *self, int32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot08 = (uint32_t *)(frame + 0x08);
    uint32_t *slot0c = (uint32_t *)(frame + 0x0c);
    uint32_t *slot10 = (uint32_t *)(frame + 0x10);
    uint32_t *slot14 = (uint32_t *)(frame + 0x14);
    uint32_t *slot18 = (uint32_t *)(frame + 0x18);
    uint8_t *sub = self + 0x10;
    uint32_t idx, vt, obj, tbl, base;
    uint32_t x, y, diff, ret;
    int32_t width;

    *slot08 = 1;

    obj = FIELD(uint32_t, self, 0x60);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0), obj, (uint32_t)(uintptr_t)slot08);

    idx = *slot08;

    vt = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x08), (uint32_t)(uintptr_t)sub, idx, 0xffffffffu);

    base = FIELD(uint32_t, sub, 0x28);
    *(uint32_t *)(uintptr_t)(base + idx * 4) = 0;

    tbl = FIELD(uint32_t, sub, 0x60);
    obj = FIELD(uint32_t, tbl + idx * 8, 0x04);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x38), obj,
              (uint32_t)(uintptr_t)slot0c,
              (uint32_t)(uintptr_t)slot18);

    CALL_THIS(0x4618f0, (uint32_t)(uintptr_t)self,
              (uint32_t)(uintptr_t)slot10,
              (uint32_t)(uintptr_t)slot14);

    width = (int32_t)*slot0c;
    x = *slot10 - (uint32_t)(width / 2) + 0x3c;

    vt = FIELD(uint32_t, self, 0xf0);
    ret = CALL_THIS(FIELD(uint32_t, vt, 0x2c), (uint32_t)(uintptr_t)(self + 0xf0));

    diff = (uint32_t)arg - ret;
    y = diff + (*slot14 + (diff << 4)) + 0x5d;

    return CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), x, y);
}
