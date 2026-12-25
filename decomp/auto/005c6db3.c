#include "../decomp.h"

/* CRT _getptd: returns the per-thread data block, allocating it on first use */
GAME_FN(0x5c6db3, CDECLCALL, uint32_t *, getptd_5c6db3, (void)) {
    uint32_t err = WIN32(GetLastError);
    uint32_t *ptd = (uint32_t *)WIN32(TlsGetValue, GAME_VAR(uint32_t, 0x5f0fc0));
    if (ptd == NULL) {
        ptd = (uint32_t *)CALL(calloc_5c50f2, 1, 0x74);
        if (ptd != NULL
            && WIN32(TlsSetValue, GAME_VAR(uint32_t, 0x5f0fc0), ptd) != 0) {
            CALL(sub_5c6da0, ptd);
            uint32_t tid = WIN32(GetCurrentThreadId);
            ptd[1] = 0xffffffff;
            ptd[0] = tid;
        } else {
            CALL(amsg_exit, 0x10);
        }
    }
    WIN32(SetLastError, err);
    return ptd;
}
