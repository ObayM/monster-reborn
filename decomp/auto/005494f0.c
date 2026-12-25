#include "../decomp.h"

/* sets a one-time init flag and registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x5494f0, CDECLCALL, uint32_t, AssetList_StaticInit2, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
