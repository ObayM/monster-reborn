#include "../decomp.h"

/* one-time initialization via SetMbcp_5c5337 */
GAME_FN(0x5c570f, CDECLCALL, void, sub_5c570f, (void)) {
    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL(SetMbcp_5c5337, 0xfffffffd);
        GAME_VAR(uint32_t, 0xa59704) = 1;
    }
}
