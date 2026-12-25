#include "../decomp.h"

/* sets a one-time init flag and registers callback Static_DoNothing */
GAME_FN(0x45e210, CDECLCALL, uint32_t, HelpTip_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
