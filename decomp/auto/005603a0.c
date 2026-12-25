#include "../decomp.h"

GAME_FN(0x5603a0, CDECLCALL, uint32_t, SoundList_StaticInit3, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        StaticInit_Guard = flag;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
