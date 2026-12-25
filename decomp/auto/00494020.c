#include "../decomp.h"

/* HWND of this thread's program, 0 if there is none. */
GAME_FN(0x494020, CDECLCALL, uint32_t, WinApp_GetCurrentWindow, (void)) {
    uint32_t obj = CALL(ThreadTable_GetApp);
    if (obj == 0) {
        return 0;
    }
    return *(uint32_t *)(obj + 0x1c);
}
