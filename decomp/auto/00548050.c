#include "../decomp.h"

/* marks global state once and registers a callback/function pointer */
GAME_FN(0x548050, CDECLCALL, uint32_t, Pad_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
