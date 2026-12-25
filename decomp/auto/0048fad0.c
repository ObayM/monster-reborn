#include "../decomp.h"

/* registers a callback if not already registered */
GAME_FN(0x48fad0, CDECLCALL, uint32_t, SharedRef_StaticInitModule, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
