#include "../decomp.h"

/* passes two bytes of its uninitialized stack slot to ComMap_Construct */
GAME_FN(0x495530, CDECLCALL, uint32_t, Com_ConstructCounts, (void)) {
    uint8_t local2 = ORIG_STACK(uint8_t, 0x2);
    uint8_t local3 = ORIG_STACK(uint8_t, 0x3);
    return CALL(ComMap_Construct, (void *)0x5f34e0, &local3, &local2);
}
