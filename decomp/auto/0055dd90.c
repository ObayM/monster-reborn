#include "../decomp.h"

/* passes two adjacent scratch bytes to a thiscall helper */
GAME_FN(0x55dd90, CDECLCALL, uint32_t, SoundSet_ConstructGlobal, (void)) {
    uint8_t buf[2];
    buf[0] = ORIG_STACK(uint8_t, 0x2);
    buf[1] = ORIG_STACK(uint8_t, 0x3);
    return CALL(SoundSet_Construct, (uint8_t *)0xa536f8, &buf[1], &buf[0]);
}
