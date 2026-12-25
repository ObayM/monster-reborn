#include "../decomp.h"

/* sets a one-time init flag, then invokes the callback registrar with a function pointer */
GAME_FN(0x546d40, CDECLCALL, uint32_t, Picture_StaticInit2, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
