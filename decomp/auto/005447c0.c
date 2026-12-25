#include "../decomp.h"

/* resolves the Toolhelp32 process-snapshot APIs; returns 0 when all three are available, else 1 */
GAME_FN(0x5447c0, THISCALL, uint32_t, WindowFinder_LoadToolhelp, (uint32_t *self)) {
    uint32_t hModule = WIN32(GetModuleHandleA, (const char *)STR(0x5ecab4, "KERNEL32.DLL"));

    if (hModule != 0) {
        uint32_t procAddr = IMPORT(GetProcAddress);

        self[0x10 / 4] = CALL_STD(procAddr, hModule, (const char *)STR(0x5eca98, "CreateToolhelp32Snapshot"));
        self[0x14 / 4] = CALL_STD(procAddr, hModule, (const char *)STR(0x5eca88, "Process32First"));
        self[0x18 / 4] = CALL_STD(procAddr, hModule, (const char *)STR(0x5eca78, "Process32Next"));
    }

    if (self[0x14 / 4] != 0 && self[0x18 / 4] != 0 && self[0x10 / 4] != 0) {
        return 0;
    }
    return 1;
}
