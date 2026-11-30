#include "../decomp.h"

/* initialize global object at 0x5f25e8 */
GAME_FN(0x40f150, CDECLCALL, uint32_t, sub_40f150, (void)) {
    GAME_VAR(uint32_t, 0x5f25e8) = 0x5da560;
    GAME_VAR(uint32_t, 0x5f2fac) = 0x271;
    return 0x5f25e8;
}
