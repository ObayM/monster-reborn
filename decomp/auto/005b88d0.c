#include "../decomp.h"

/* returns 1 if any of the three tracked value pairs differ, else 0 */
GAME_FN(0x5b88d0, CDECLCALL, uint32_t, sub_5b88d0, (void)) {
    if (GAME_VAR(uint32_t, 0xa55064) == GAME_VAR(uint32_t, 0xa5504c)
        && GAME_VAR(uint32_t, 0xa5505c) == GAME_VAR(uint32_t, 0xa55044)
        && GAME_VAR(uint32_t, 0xa55060) == GAME_VAR(uint32_t, 0xa55048)) {
        return 0;
    }
    return 1;
}
