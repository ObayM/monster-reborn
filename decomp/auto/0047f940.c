#include "../decomp.h"

/* sets a one-time init flag, then calls the registration routine with function Static_DoNothing */
GAME_FN(0x47f940, CDECLCALL, uint32_t, MainWindow_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
