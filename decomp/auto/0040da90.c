#include "../decomp.h"

/* Marks the module initialized and registers a callback with the runtime */
GAME_FN(0x40da90, CDECLCALL, uint32_t, AffectMarks_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
