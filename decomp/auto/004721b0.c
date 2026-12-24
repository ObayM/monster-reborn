#include "../decomp.h"

/* places something on screen using the item selected from this->+0x60 */
GAME_FN(0x4721b0, THISCALL, uint32_t, sub_4721b0_4721b0, (uint8_t *self, uint32_t arg)) {
    uint32_t *loc = (uint32_t *)((uint8_t *)guest_frame() + 0x8);
    uint8_t *sub = self + 0x10;
    uint32_t objA, idx, tbl, obj, ret, v, xpos, y;
    uint32_t *vt;
    int32_t half;

    loc[0] = 1;
    objA = FIELD(uint32_t, self, 0x60);
    vt = (uint32_t *)FIELD(uint32_t, objA, 0);
    CALL_THIS(vt[0], objA, (uint32_t)(uintptr_t)&loc[0]);

    idx = loc[0];
    vt = (uint32_t *)FIELD(uint32_t, sub, 0);
    CALL_THIS(vt[2], (uint32_t)(uintptr_t)sub, idx, 0xffffffffu);

    ((uint32_t *)FIELD(uint32_t, sub, 0x28))[loc[0]] = 0;

    tbl = FIELD(uint32_t, sub, 0x60);
    obj = ((uint32_t *)tbl)[loc[0] * 2 + 1];
    vt = (uint32_t *)FIELD(uint32_t, obj, 0);
    CALL_THIS(vt[0x38 / 4], obj,
              (uint32_t)(uintptr_t)&loc[1], (uint32_t)(uintptr_t)&loc[4]);

    CALL_THIS(0x4618f0, (uint32_t)(uintptr_t)self,
              (uint32_t)(uintptr_t)&loc[2], (uint32_t)(uintptr_t)&loc[3]);

    half = (int32_t)loc[1] / 2;
    xpos = loc[2] - (uint32_t)half + 0x3c;

    vt = (uint32_t *)FIELD(uint32_t, self, 0xf0);
    ret = CALL_THIS(vt[0x2c / 4], (uint32_t)(uintptr_t)(self + 0xf0));

    v = arg - ret;
    y = v + (loc[3] + (v << 4)) + 0x5d;

    return CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), xpos, y);
}
