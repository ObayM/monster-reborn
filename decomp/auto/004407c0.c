#include "../decomp.h"

/* resets two flags and updates the view position centered on the current coordinates */
GAME_FN(0x4407c0, THISCALL, uint32_t, sub_4407c0, (uint8_t *self)) {
    *(uint8_t *)(self + 0xec) = 1;
    *(uint8_t *)(self + 0x1a4) = 1;

    int32_t width = *(int32_t *)(self + 0x30);
    int32_t half = width / 2;
    int32_t x = *(int32_t *)(self + 0x1c) - 0x32;
    int32_t y = half + *(int32_t *)(self + 0x20) - 0x32;

    return CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), (uint32_t)x, (uint32_t)y);
}
