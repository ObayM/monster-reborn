#include "../decomp.h"

GAME_FN(0x4149f0, CDECLCALL, uint32_t, BustUpSummon_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
