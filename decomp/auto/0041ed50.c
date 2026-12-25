#include "../decomp.h"

/* registers a callback once */
GAME_FN(0x41ed50, CDECLCALL, uint32_t, CardPicture_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
