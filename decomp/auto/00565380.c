#include "../decomp.h"

GAME_FN(0x565380, THISCALL, uint32_t, Timer_Destroy, (uint32_t *self)) {
    volatile uint32_t *key_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x8);
    volatile uint32_t *iter_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0xc);
    volatile uint32_t *out_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);
    uint32_t last, first;

    *(volatile uint32_t *)self = STR(0x5dcdf4, "`SV");
    *key_slot = (uint32_t)self;

    last = CALL(TimerSet_UpperBound, 0xa53718, (uint32_t)key_slot);
    first = CALL(TimerSet_LowerBound, 0xa53718, (uint32_t)key_slot);

    *iter_slot = first;
    while (*iter_slot != last) {
        CALL(TimerSet_Next, (uint32_t)iter_slot);
    }

    return CALL(TimerSet_EraseRange, 0xa53718, (uint32_t)out_slot, first, last);
}
