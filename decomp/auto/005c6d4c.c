#include "../decomp.h"

/* CRT per-thread data init: allocates the TLS slot and the main thread's data block */
GAME_FN(0x5c6d4c, CDECLCALL, uint32_t, Crt_InitThreadData, (void)) {
    CALL(Crt_InitCriticalSections);
    Thread_TlsSlot = WIN32(TlsAlloc);
    if (Thread_TlsSlot == 0xffffffff) return 0;
    uint32_t ptd = CALL(Crt_Calloc, 1, 0x74);
    if (ptd == 0) return 0;
    if (WIN32(TlsSetValue, Thread_TlsSlot, ptd) == 0) return 0;
    CALL(Crt_InitPtd, ptd);
    uint32_t tid = WIN32(GetCurrentThreadId);
    FIELD(uint32_t, ptd, 4) |= 0xffffffff;
    FIELD(uint32_t, ptd, 0) = tid;
    return 1;
}
