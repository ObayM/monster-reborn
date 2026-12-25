#include "../decomp.h"

/* sets a one-time flag and registers a callback */
GAME_FN(0x480970, CDECLCALL, uint32_t, PhaseName_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
