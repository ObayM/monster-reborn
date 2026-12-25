#include "../decomp.h"

/* Sets bit 0 of a global flag and registers callback Static_DoNothing with Exit_Register */
GAME_FN(0x54a370, CDECLCALL, uint32_t, Memory_StaticInit5, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
