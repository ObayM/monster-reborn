#include "../decomp.h"

/* frees per-thread CRT data (mtdata) for the given or current thread, then clears the TLS slot */
GAME_FN(0x5c6e1a, CDECLCALL, void, Crt_FreePtd, (void *ptd)) {
    if (Thread_TlsSlot == 0xffffffff) {
        return;
    }
    if (ptd != NULL || (ptd = (void *)WIN32(TlsGetValue, Thread_TlsSlot)) != NULL) {
        uint32_t v;
        v = FIELD(uint32_t, ptd, 0x24);
        if (v != 0) CALL(Crt_Free, v);
        v = FIELD(uint32_t, ptd, 0x28);
        if (v != 0) CALL(Crt_Free, v);
        v = FIELD(uint32_t, ptd, 0x30);
        if (v != 0) CALL(Crt_Free, v);
        v = FIELD(uint32_t, ptd, 0x38);
        if (v != 0) CALL(Crt_Free, v);
        v = FIELD(uint32_t, ptd, 0x40);
        if (v != 0) CALL(Crt_Free, v);
        v = FIELD(uint32_t, ptd, 0x44);
        if (v != 0) CALL(Crt_Free, v);
        v = FIELD(uint32_t, ptd, 0x50);
        if (v != ADDR(Crt_DefaultXcptCode)) CALL(Crt_Free, v);
        CALL(Crt_Free, (uint32_t)ptd);
    }
    WIN32(TlsSetValue, Thread_TlsSlot, 0);
}
