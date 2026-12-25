#include "../decomp.h"

/* sets a global flag and registers a callback */
GAME_FN(0x45e640, CDECLCALL, uint32_t, Janken_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
