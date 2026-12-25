#include "../decomp.h"

/* sets the object's vtable then erases the lower-bound range in the global container at 0xa53718 */
GAME_FN(0x565380, THISCALL, uint32_t, sub_565380, (uint32_t *self)) {
    volatile uint32_t *key_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x8);
    volatile uint32_t *iter_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0xc);
    volatile uint32_t *out_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);
    uint32_t last, first;

    *(volatile uint32_t *)self = 0x5dcdf4;
    *key_slot = (uint32_t)self;

    last = CALL(Tree_LowerBound, 0xa53718, (uint32_t)key_slot);
    first = CALL(Map_LowerBound_5661a0, 0xa53718, (uint32_t)key_slot);

    *iter_slot = first;
    while (*iter_slot != last) {
        CALL(MapIter_Increment_566030, (uint32_t)iter_slot);
    }

    return CALL(Tree_EraseRange_565650, 0xa53718, (uint32_t)out_slot, first, last);
}
