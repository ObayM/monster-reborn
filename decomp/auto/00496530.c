#include "../decomp.h"

/* sets a one-time initialization bit and invokes a registration routine */
GAME_FN(0x496530, CDECLCALL, uint32_t, Processor_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
