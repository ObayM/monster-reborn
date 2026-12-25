#include "../decomp.h"

/* sets a one-time flag and calls the registration routine with Static_DoNothing */
GAME_FN(0x55c460, CDECLCALL, uint32_t, SceneStack_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
