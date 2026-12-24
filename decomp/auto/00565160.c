#include "../decomp.h"

/* initializes the global timer state using timeGetDevCaps and returns 0xa53728 */
GAME_FN(0x565160, CDECLCALL, uint32_t, InitTimerCaps_565160, (void)) {
    uint32_t result = CALL_STD(GAME_VAR(uint32_t, 0x5da31c), 0xa53730u, 8u);

    if (result == 0 && GAME_VAR(uint32_t, 0xa53730) < 10u) {
        GAME_VAR(uint8_t, 0xa53738) = 1;
        return 0xa53728u;
    }

    GAME_VAR(uint32_t, 0xa53730) = 1;
    GAME_VAR(uint8_t, 0xa53738) = 0;
    return 0xa53728u;
}
