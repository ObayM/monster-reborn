#include "../decomp.h"

/* marks a global flag and invokes a cleanup/init routine with a function pointer */
GAME_FN(0x444460, CDECLCALL, uint32_t, Match_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
