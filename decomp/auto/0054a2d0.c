#include "../decomp.h"

/* frees a pointer outside the 64K block range or records its block index under the lock */
GAME_FN(0x54a2d0, CDECLCALL, void, sub_54a2d0, (uint32_t param_1)) {
    uint32_t esi = param_1 - GAME_VAR(uint32_t, 0xa52e5c);
    uint32_t ecx = GAME_VAR(uint32_t, 0xa52e64);
    if (ecx != 0) {
        CALL(CriticalSection_Enter, ecx);
        ecx = GAME_VAR(uint32_t, 0xa52e64);
    }
    if ((int32_t)esi < 0 || (int32_t)esi >= 0x10000) {
        if (ecx != 0)
            CALL(CriticalSection_Leave, ecx);
        CALL(CrtFree_5c50aa, param_1);
        return;
    }
    int32_t adj = ((int32_t)esi >> 31) & 0xf;
    uint32_t val = (uint32_t)(((int32_t)esi + adj) >> 4);
    uint32_t idx = GAME_VAR(uint32_t, 0xa4ee58);
    ((uint32_t *)0xa4ee5c)[idx] = val;
    idx++;
    GAME_VAR(uint32_t, 0xa4ee58) = idx;
    if (ecx != 0)
        CALL(CriticalSection_Leave, ecx);
}
