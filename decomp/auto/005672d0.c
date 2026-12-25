#include "../decomp.h"

/* the MSVC static-init guard: on the first run, register the do-nothing cleanup */
GAME_FN(0x5672d0, CDECLCALL, uint32_t, Window_StaticInit, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
