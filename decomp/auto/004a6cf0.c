#include "../decomp.h"

/* sets a one-time init flag at StaticInit_Guard and registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x4a6cf0, CDECLCALL, uint32_t, RectList_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = *flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
