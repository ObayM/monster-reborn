#include "../decomp.h"

GAME_FN(0x5603a0, CDECLCALL, uint32_t, SoundList_StaticInit3, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
