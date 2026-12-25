#include "../decomp.h"

/* runs the static initializer once: registers the do-nothing exit callback */
GAME_FN(0x547750, CDECLCALL, uint32_t, Tween_StaticInit2, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
