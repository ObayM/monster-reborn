#include "../decomp.h"

/* invokes a method on the global object at 0x5f3328 with two scratch byte pointers */
GAME_FN(0x45d290, CDECLCALL, uint32_t, sub_45d290, (void)) {
    uint8_t slot[4];
    slot[0] = ORIG_STACK(uint8_t, 0);
    slot[1] = ORIG_STACK(uint8_t, 1);
    slot[2] = ORIG_STACK(uint8_t, 2);
    slot[3] = ORIG_STACK(uint8_t, 3);
    return CALL_THIS(0x45d420, (uint8_t *)0x5f3328, &slot[3], &slot[2]);
}
