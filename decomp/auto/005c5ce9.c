#include "../decomp.h"

/* CRT thread start routine: stores the thread data in TLS, runs the user thread function, then exits the thread */
GAME_FN(0x5c5ce9, STDCALL, uint32_t, Thread_StartRoutine, (void *ptd)) {
    if (!WIN32(TlsSetValue, Thread_TlsSlot, ptd)) {
        CALL(Crt_FatalExit, 0x10);
    }
    if (Crt_ThreadStartHook != 0) {
        CALL_CDECL(Crt_ThreadStartHook);
    }
    CALL_CDECL(FIELD(uint32_t, ptd, 0x48), FIELD(uint32_t, ptd, 0x4c));
    CALL(CRT_EndThread);
    return 0;
}
