#include "../decomp.h"

/* the one-time initialisation guard for the pad module, plus the exit registration */
GAME_FN(0x548050, CDECLCALL, uint32_t, Pad_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
