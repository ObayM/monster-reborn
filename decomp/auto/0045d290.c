#include "../decomp.h"

/* invokes a method on the global object at ObjectList_Set with two scratch byte pointers */
GAME_FN(0x45d290, CDECLCALL, uint32_t, ObjectList_ConstructSet, (void)) {
    uint8_t slot[4];
    slot[0] = ORIG_STACK(uint8_t, 0);
    slot[1] = ORIG_STACK(uint8_t, 1);
    slot[2] = ORIG_STACK(uint8_t, 2);
    slot[3] = ORIG_STACK(uint8_t, 3);
    return CALL(ObjectList_ConstructSetBody, (uint8_t *)ADDR(ObjectList_Set), &slot[3], &slot[2]);
}
