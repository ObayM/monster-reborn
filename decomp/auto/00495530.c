#include "../decomp.h"

/* passes two bytes of its uninitialized stack slot to sub_495720 */
GAME_FN(0x495530, CDECLCALL, uint32_t, sub_495530, (void)) {
    uint8_t local2 = ORIG_STACK(uint8_t, 0x2);
    uint8_t local3 = ORIG_STACK(uint8_t, 0x3);
    return CALL_THIS(0x495720, (void *)0x5f34e0, &local3, &local2);
}
