#include "../decomp.h"

GAME_FN(0x567470, CDECLCALL, uint32_t, WindowHandlers_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
