#include "../decomp.h"

/* claims global owner slot and invokes subobject vtable[3], or invokes vtable[1] and sleeps until signalled */
GAME_FN(0x493a40, THISCALL, uint32_t, sub_493a40, (uint8_t *self)) {
    uint32_t owner = GAME_VAR(uint32_t, 0x5f3474);
    uint8_t *sub = self + 4;
    if (owner == 0) {
        GAME_VAR(uint32_t, 0x5f3474) = (uint32_t)self;
        return CALL_THIS(((uint32_t *)*(uint32_t *)sub)[3], sub);
    }
    if ((uint32_t)self == owner) {
        return CALL_THIS(((uint32_t *)*(uint32_t *)sub)[3], sub);
    }
    *(volatile int32_t *)(self + 0x88) = -1;
    if (CALL_THIS(((uint32_t *)*(uint32_t *)sub)[1], sub) != 0) {
        return 1;
    }
    while (*(volatile uint8_t *)(self + 0x84) == 0 && *(volatile int32_t *)(self + 0x88) < 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), 100);
    }
    return 0;
}
