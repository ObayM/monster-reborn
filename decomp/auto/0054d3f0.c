#include "../decomp.h"

/* Sets a one-time global flag and passes Static_DoNothing to the registrar at Exit_Register. */
GAME_FN(0x54d3f0, CDECLCALL, uint32_t, Movie_StaticInit3, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
