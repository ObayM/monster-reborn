#include "../decomp.h"

/* CRT thread start routine: stores the thread data in TLS, runs the user thread function, then exits the thread */
GAME_FN(0x5c5ce9, STDCALL, uint32_t, Thread_StartRoutine, (void *ptd)) {
    if (!WIN32(TlsSetValue, Thread_TlsSlot, ptd)) {
        CALL(Crt_FatalExit, 0x10);
    }
    if (GAME_VAR(uint32_t, 0x5f0c5c) != 0) {
        CALL_CDECL(GAME_VAR(uint32_t, 0x5f0c5c));
    }
    CALL_CDECL(FIELD(uint32_t, ptd, 0x48), FIELD(uint32_t, ptd, 0x4c));
    CALL(CRT_EndThread);
    return 0;
}
