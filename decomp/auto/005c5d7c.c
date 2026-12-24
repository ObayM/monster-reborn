#include "../decomp.h"

/* CRT thread exit: calls optional hook, frees per-thread data, closes thread handle, ExitThread(0) */
GAME_FN(0x5c5d7c, CDECLCALL, uint32_t, CRT_EndThread_5c5d7c, (void)) {
    uint32_t hook = GAME_VAR(uint32_t, 0x5f0c60);
    if (hook != 0) {
        CALL_CDECL(hook);
    }
    uint32_t p = CALL_CDECL(0x5c6db3);
    if (p == 0) {
        CALL_CDECL(0x5c5f60, 0x10);
    }
    uint32_t h = FIELD(uint32_t, p, 4);
    if (h != 0xffffffff) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h);
    }
    CALL_CDECL(0x5c6e1a, p);
    return CALL_STD(GAME_VAR(uint32_t, 0x5da148), 0);
}
