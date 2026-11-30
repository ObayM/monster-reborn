#include "../decomp.h"

/* frees per-thread CRT data (mtdata) for the given or current thread, then clears the TLS slot */
GAME_FN(0x5c6e1a, CDECLCALL, void, CrtFreeThreadData_5c6e1a, (void *ptd)) {
    if (GAME_VAR(uint32_t, 0x5f0fc0) == 0xffffffff) {
        return;
    }
    if (ptd != NULL || (ptd = (void *)CALL_STD(GAME_VAR(uint32_t, 0x5da12c), GAME_VAR(uint32_t, 0x5f0fc0))) != NULL) {
        uint32_t v;
        v = FIELD(uint32_t, ptd, 0x24);
        if (v != 0) CALL_CDECL(0x5c50aa, v);
        v = FIELD(uint32_t, ptd, 0x28);
        if (v != 0) CALL_CDECL(0x5c50aa, v);
        v = FIELD(uint32_t, ptd, 0x30);
        if (v != 0) CALL_CDECL(0x5c50aa, v);
        v = FIELD(uint32_t, ptd, 0x38);
        if (v != 0) CALL_CDECL(0x5c50aa, v);
        v = FIELD(uint32_t, ptd, 0x40);
        if (v != 0) CALL_CDECL(0x5c50aa, v);
        v = FIELD(uint32_t, ptd, 0x44);
        if (v != 0) CALL_CDECL(0x5c50aa, v);
        v = FIELD(uint32_t, ptd, 0x50);
        if (v != 0x5f1ec8) CALL_CDECL(0x5c50aa, v);
        CALL_CDECL(0x5c50aa, (uint32_t)ptd);
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da14c), GAME_VAR(uint32_t, 0x5f0fc0), 0);
}
