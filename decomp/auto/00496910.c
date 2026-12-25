#include "../types/std.h"

/* 0xff if the point is inside its size. */
GAME_FN(0x496910, THISCALL, uint32_t, Drawable_ContainsPoint, (void *self, int32_t x, int32_t y)) {
    uint8_t *slot0 = (uint8_t *)guest_frame() + 0x0; /* [esp] after prologue: first out param */
    uint8_t *slot1 = (uint8_t *)guest_frame() + 0x4; /* [esp+4]: second out param */

    /* the original passes pointers to its own stack slots, which the callee writes */
    VCALL(self, 0x38, slot0, slot1);

    if (x < 0 || x >= *(int32_t *)slot0)
        return 0;
    if (y < 0 || y >= *(int32_t *)slot1)
        return 0;
    return 0xff;
}
