#include "../decomp.h"

/* The usual static-init guard, then an empty entry in the at-exit list. */
GAME_FN(0x562fc0, CDECLCALL, uint32_t, TextImage_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
