#include "../decomp.h"

/* passes two adjacent scratch bytes to a thiscall helper */
GAME_FN(0x55dd90, CDECLCALL, uint32_t, SoundSet_ConstructGlobal, (void)) {
    uint8_t guard[2];
    guard[0] = ORIG_STACK(uint8_t, 0x2);
    guard[1] = ORIG_STACK(uint8_t, 0x3);
    return CALL(SoundSet_Construct, &Sound_Set, &guard[1], &guard[0]);
}
