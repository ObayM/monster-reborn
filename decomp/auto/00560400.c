#include "../decomp.h"

GAME_FN(0x560400, CDECLCALL, uint32_t, SoundList_StaticInit5, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
