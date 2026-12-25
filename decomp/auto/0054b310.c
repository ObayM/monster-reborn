#include "../decomp.h"

/* one-time init guard, then registers the do-nothing cleanup like a static object's destructor would */
GAME_FN(0x54b310, CDECLCALL, uint32_t, Mouse_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
