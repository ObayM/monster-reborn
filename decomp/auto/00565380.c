#include "../decomp.h"

GAME_FN(0x565380, THISCALL, uint32_t, Timer_Destroy, (uint32_t *self)) {
    volatile uint32_t *key_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x8);
    volatile uint32_t *iter_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0xc);
    volatile uint32_t *out_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);

    *(volatile uint32_t *)self = ADDR(Timer_Vtable);
    *key_slot = (uint32_t)self;

    uint32_t last = CALL(TimerSet_UpperBound, ADDR(Timer_Set), (uint32_t)key_slot);
    uint32_t first = CALL(TimerSet_LowerBound, ADDR(Timer_Set), (uint32_t)key_slot);

    *iter_slot = first;
    while (*iter_slot != last) {
        CALL(TimerSet_Next, (uint32_t)iter_slot);
    }

    return CALL(TimerSet_EraseRange, ADDR(Timer_Set), (uint32_t)out_slot, first, last);
}
