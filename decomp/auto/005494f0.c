#include "../decomp.h"

/* sets a one-time init flag and registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x5494f0, CDECLCALL, uint32_t, AssetList_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
