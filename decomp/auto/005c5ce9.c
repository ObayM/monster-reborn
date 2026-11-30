#include "../decomp.h"

/* CRT thread start routine: stores the thread data in TLS, runs the user thread function, then exits the thread */
GAME_FN(0x5c5ce9, STDCALL, uint32_t, CrtThreadStart_5c5ce9, (void *ptd)) {
    if (!CALL_STD(GAME_VAR(uint32_t, 0x5da14c), GAME_VAR(uint32_t, 0x5f0fc0), ptd)) {
        CALL_CDECL(0x5c5f60, 0x10);
    }
    if (GAME_VAR(uint32_t, 0x5f0c5c) != 0) {
        CALL_CDECL(GAME_VAR(uint32_t, 0x5f0c5c));
    }
    CALL_CDECL(FIELD(uint32_t, ptd, 0x48), FIELD(uint32_t, ptd, 0x4c));
    CALL_CDECL(0x5c5d7c);
    return 0;
}
