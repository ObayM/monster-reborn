#include "../decomp.h"

/* marks as initialized and registers callback Static_DoNothing */
GAME_FN(0x544590, CDECLCALL, uint32_t, WindowFinder_StaticInit2, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
