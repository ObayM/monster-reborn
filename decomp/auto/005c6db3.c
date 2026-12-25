#include "../decomp.h"

/* CRT _getptd: returns the per-thread data block, allocating it on first use */
GAME_FN(0x5c6db3, CDECLCALL, uint32_t *, Crt_GetPtd, (void)) {
    uint32_t err = WIN32(GetLastError);
    uint32_t *ptd = (uint32_t *)WIN32(TlsGetValue, Thread_TlsSlot);
    if (ptd == NULL) {
        ptd = (uint32_t *)CALL(Crt_Calloc, 1, 0x74);
        if (ptd != NULL
            && WIN32(TlsSetValue, Thread_TlsSlot, ptd) != 0) {
            CALL(Crt_InitPtd, ptd);
            uint32_t tid = WIN32(GetCurrentThreadId);
            ptd[1] = 0xffffffff;
            ptd[0] = tid;
        } else {
            CALL(Crt_FatalExit, 0x10);
        }
    }
    WIN32(SetLastError, err);
    return ptd;
}
