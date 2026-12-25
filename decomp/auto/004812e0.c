#include "../decomp.h"

/* checks 6 timed entries against the current clock pair; returns the first one in the 3..56 window, else -1 */
GAME_FN(0x4812e0, THISCALL, int32_t, PhaseButtons_HitTest, (void *self)) {
    int32_t clock_a = 0, clock_b = 0;
    uint32_t *vtbl = *(uint32_t **)self;
    if ((uint8_t)CALL_THIS(vtbl[1], self) != 0)
        return -1;
    void *mouse = GAME_VAR(void *, ADDR(Mouse_Object));
    uint32_t *mouse_vtbl = *(uint32_t **)mouse;
    CALL_THIS(mouse_vtbl[1], mouse, &clock_a, &clock_b);
    int32_t *entry = (int32_t *)(FIELD(uint32_t, self, 0xc0) + 4);
    clock_a += *entry / -1000;
    if (clock_a < 0 || clock_a >= 0x1d)
        return -1;
    for (int32_t index = 0; index < 6; index++) {
        int32_t elapsed = clock_b - (*entry % 1000);
        if (elapsed >= 3 && elapsed < 0x39)
            return index;
        entry += 2;
    }
    return -1;
}
