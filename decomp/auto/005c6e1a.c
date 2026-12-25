#include "../decomp.h"

/* frees the per-thread CRT data block of the given or current thread, then clears the TLS slot */
GAME_FN(0x5c6e1a, CDECLCALL, void, Crt_FreePtd, (void *ptd)) {
    if (Thread_TlsSlot == 0xffffffff) return;
    if (ptd == NULL) ptd = (void *)WIN32(TlsGetValue, Thread_TlsSlot);
    if (ptd != NULL) {
        uint32_t alloc;
        alloc = FIELD(uint32_t, ptd, 0x24);
        if (alloc != 0) CALL(Crt_Free, alloc);
        alloc = FIELD(uint32_t, ptd, 0x28);
        if (alloc != 0) CALL(Crt_Free, alloc);
        alloc = FIELD(uint32_t, ptd, 0x30);
        if (alloc != 0) CALL(Crt_Free, alloc);
        alloc = FIELD(uint32_t, ptd, 0x38);
        if (alloc != 0) CALL(Crt_Free, alloc);
        alloc = FIELD(uint32_t, ptd, 0x40);
        if (alloc != 0) CALL(Crt_Free, alloc);
        alloc = FIELD(uint32_t, ptd, 0x44);
        if (alloc != 0) CALL(Crt_Free, alloc);
        /* the atexit table is a static, never freed */
        alloc = FIELD(uint32_t, ptd, 0x50);
        if (alloc != 0x5f1ec8) CALL(Crt_Free, alloc);
        CALL(Crt_Free, ptd);
    }
    WIN32(TlsSetValue, Thread_TlsSlot, 0);
}
