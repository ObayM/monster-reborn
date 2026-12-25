#include "../decomp.h"

/* CRT per-thread data init: allocates TLS slot and the main thread's data block */
GAME_FN(0x5c6d4c, CDECLCALL, uint32_t, Crt_InitThreadData, (void)) {
    uint32_t p;
    CALL(Crt_InitCriticalSections);
    Thread_TlsSlot = WIN32(TlsAlloc);
    if (Thread_TlsSlot != 0xffffffff) {
        p = CALL(Crt_Calloc, 1, 0x74);
        if (p != 0) {
            if (WIN32(TlsSetValue, Thread_TlsSlot, p) != 0) {
                CALL(Crt_InitPtd, p);
                uint32_t tid = WIN32(GetCurrentThreadId);
                FIELD(uint32_t, p, 4) |= 0xffffffff;
                FIELD(uint32_t, p, 0) = tid;
                return 1;
            }
        }
    }
    return 0;
}
