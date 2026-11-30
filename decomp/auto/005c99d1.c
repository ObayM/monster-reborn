#include "../decomp.h"

/* returns 1 if running on a Windows NT-family OS (platform id == VER_PLATFORM_WIN32_NT) */
GAME_FN(0x5c99d1, CDECLCALL, uint32_t, IsWinNT_5c99d1, (void)) {
    uint32_t info[0x94 / 4];
    info[0] = 0x94;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da0fc), (uint32_t)info) != 0 && info[4] == 2) {
        return 1;
    }
    return 0;
}
