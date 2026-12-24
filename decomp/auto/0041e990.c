#include "../decomp.h"

/* inserts a 16-byte temporary built in its argument slots, retags its first word, then destroys or relinks it */
GAME_FN(0x41e990, THISCALL, void, sub_41e990, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    volatile uint32_t *slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);

    CALL_THIS(0x41ea20, self, FIELD(uint32_t, self, 8), 1, (uint32_t)(uintptr_t)slot);
    slot[0] = 0x5da440;

    uint32_t target = slot[2];
    if (target != 0) {
        if (target == (uint32_t)(uintptr_t)slot) {
            uint32_t obj = slot[1];
            if (obj != 0) {
                uint32_t vtbl = *(volatile uint32_t *)(uintptr_t)obj;
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0), (void *)(uintptr_t)obj, 1);
                return;
            }
        } else {
            *(volatile uint32_t *)(uintptr_t)(target + 0xc) = slot[3];
            uint32_t ptr2 = slot[3];
            uint32_t val2 = slot[2];
            *(volatile uint32_t *)(uintptr_t)(ptr2 + 8) = val2;
        }
    }
}
