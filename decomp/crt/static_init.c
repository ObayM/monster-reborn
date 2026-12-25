/* Empty exit callback */
#include "../decomp.h"

GAME_FN(0x4481f0, CDECLCALL, void, Static_DoNothing, (void)) {
}

GAME_EMPTY_INIT(0x486260, SharedRef_StaticInit)

GAME_FN(0x4867c0, CDECLCALL, uint32_t, DuelTransition_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) {
        StaticInit_Guard |= 1;
    }
    guest_shift(4);   /* a jmp */
    return CALL(Atexit_RegisterNothing);
}

GAME_FN(0x4867e0, CDECLCALL, uint32_t, Atexit_RegisterNothing, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}
