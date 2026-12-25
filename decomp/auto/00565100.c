#include "../decomp.h"

GAME_FN(0x565100, CDECLCALL, uint32_t, Thread_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
