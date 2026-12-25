#include "../types/window_finder.h"

/* resolves the Toolhelp32 process-snapshot APIs; returns 0 when all three are available, else 1 */
GAME_FN(0x5447c0, THISCALL, uint32_t, WindowFinder_LoadToolhelp, (WindowFinder *self)) {
    uint32_t kernel32 = WIN32(GetModuleHandleA, STR(0x5ecab4, "KERNEL32.DLL"));
    if (kernel32 != 0) {
        uint32_t get_proc_address = IMPORT(GetProcAddress);
        self->create_snapshot = CALL_STD(get_proc_address, kernel32, STR(0x5eca98, "CreateToolhelp32Snapshot"));
        self->process_first = CALL_STD(get_proc_address, kernel32, STR(0x5eca88, "Process32First"));
        self->process_next = CALL_STD(get_proc_address, kernel32, STR(0x5eca78, "Process32Next"));
    }

    if (self->process_first != 0 && self->process_next != 0 && self->create_snapshot != 0)
        return 0;
    return 1;
}
