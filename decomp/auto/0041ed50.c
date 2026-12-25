#include "../decomp.h"

/* registers a callback once */
GAME_FN(0x41ed50, CDECLCALL, uint32_t, CardPicture_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
