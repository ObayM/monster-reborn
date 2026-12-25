#include "../decomp.h"

/* standard one-time init: set the guard and register an empty exit handler */
GAME_FN(0x494140, CDECLCALL, uint32_t, ThreadTable_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
