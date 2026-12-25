#include "../decomp.h"

/* CRT thread exit: calls optional hook, frees per-thread data, closes thread handle, ExitThread(0) */
GAME_FN(0x5c5d7c, CDECLCALL, uint32_t, CRT_EndThread, (void)) {
    uint32_t hook = GAME_VAR(uint32_t, 0x5f0c60);
    if (hook != 0) {
        CALL_CDECL(hook);
    }
    uint32_t p = CALL(Crt_GetPtd);
    if (p == 0) {
        CALL(Crt_FatalExit, 0x10);
    }
    uint32_t h = FIELD(uint32_t, p, 4);
    if (h != 0xffffffff) {
        WIN32(CloseHandle, h);
    }
    CALL(Crt_FreePtd, p);
    return WIN32(ExitThread, 0);
}
