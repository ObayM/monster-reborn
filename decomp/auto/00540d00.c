#include "../decomp.h"

/* same initializer again, the compiler kept two copies */
GAME_FN(0x540d00, CDECLCALL, uint32_t, Polygon_StaticInit2, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
