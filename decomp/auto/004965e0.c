#include "../decomp.h"

/* sets a once-only init flag then invokes Exit_Register with Static_DoNothing */
GAME_FN(0x4965e0, CDECLCALL, uint32_t, Processor_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        flag = (uint8_t)(flag | 1);
        StaticInit_Guard = flag;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
