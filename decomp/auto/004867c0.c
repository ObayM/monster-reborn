#include "../decomp.h"

GAME_FN(0x4867c0, CDECLCALL, uint32_t, DuelTransition_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) {
        StaticInit_Guard |= 1;
    }
    guest_shift(4);   /* a jmp */
    return CALL(Atexit_RegisterNothing);
}
