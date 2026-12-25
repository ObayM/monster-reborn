#include "../decomp.h"

GAME_FN(0x41ce70, CDECLCALL, uint32_t, CardViews_StaticInitMoves, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
