#include "../decomp.h"

/* the C library's thread exit: runs the optional hook, frees per-thread data, closes the thread handle, exits */
GAME_FN(0x5c5d7c, CDECLCALL, uint32_t, CRT_EndThread, (void)) {
    uint32_t hook = GAME_VAR(uint32_t, 0x5f0c60);
    if (hook) {
        CALL_CDECL(hook);
    }
    uint32_t ptd = CALL(Crt_GetPtd);
    if (ptd == 0) {
        CALL(Crt_FatalExit, 0x10);
    }
    uint32_t handle = FIELD(uint32_t, ptd, 4);
    if (handle != 0xffffffff) {
        WIN32(CloseHandle, handle);
    }
    CALL(Crt_FreePtd, ptd);
    return WIN32(ExitThread, 0);
}
