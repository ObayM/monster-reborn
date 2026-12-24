#include "../decomp.h"

/* resolves the Toolhelp32 process-snapshot APIs; returns 0 when all three are available, else 1 */
GAME_FN(0x5447c0, THISCALL, uint32_t, ResolveToolhelp_5447c0, (uint32_t *self)) {
    uint32_t hModule = CALL_STD(GAME_VAR(uint32_t, 0x5da078), (const char *)0x5ecab4);

    if (hModule != 0) {
        uint32_t procAddr = GAME_VAR(uint32_t, 0x5da1c8);

        self[0x10 / 4] = CALL_STD(procAddr, hModule, (const char *)0x5eca98);
        self[0x14 / 4] = CALL_STD(procAddr, hModule, (const char *)0x5eca88);
        self[0x18 / 4] = CALL_STD(procAddr, hModule, (const char *)0x5eca78);
    }

    if (self[0x14 / 4] != 0 && self[0x18 / 4] != 0 && self[0x10 / 4] != 0) {
        return 0;
    }
    return 1;
}
