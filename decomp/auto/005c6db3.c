#include "../decomp.h"

/* CRT _getptd: returns the per-thread data block, allocating it on first use */
GAME_FN(0x5c6db3, CDECLCALL, uint32_t *, getptd_5c6db3, (void)) {
    uint32_t err = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
    uint32_t *ptd = (uint32_t *)CALL_STD(GAME_VAR(uint32_t, 0x5da12c), GAME_VAR(uint32_t, 0x5f0fc0));
    if (ptd == NULL) {
        ptd = (uint32_t *)CALL_CDECL(0x5c50f2, 1, 0x74);
        if (ptd != NULL
            && CALL_STD(GAME_VAR(uint32_t, 0x5da14c), GAME_VAR(uint32_t, 0x5f0fc0), ptd) != 0) {
            CALL_CDECL(0x5c6da0, ptd);
            uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
            ptd[1] = 0xffffffff;
            ptd[0] = tid;
        } else {
            CALL_CDECL(0x5c5f60, 0x10);
        }
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da130), err);
    return ptd;
}
