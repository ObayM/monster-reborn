#include "../decomp.h"

GAME_FN(0x5603d0, CDECLCALL, uint32_t, SoundList_StaticInit4, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((1 & cl) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
