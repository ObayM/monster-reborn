#include "../decomp.h"

/* makes sure the do-nothing exit callback is registered, once */
GAME_FN(0x40cd40, CDECLCALL, uint32_t, CardAnim_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
