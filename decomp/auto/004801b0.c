#include "../decomp.h"

/* registers the do-nothing exit handler once */
GAME_FN(0x4801b0, CDECLCALL, uint32_t, NumberFont_StaticInit, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
