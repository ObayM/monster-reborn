#include "../decomp.h"

/* releases a pointer outside the managed pool, or records its aligned block index when inside it */
GAME_FN(0x54a2d0, CDECLCALL, uint32_t, Mem_FreeOrQueue_54a2d0, (uint32_t param_1)) {
    uint32_t esi = param_1 - GAME_VAR(uint32_t, 0xa52e5c);
    uint32_t ecx = GAME_VAR(uint32_t, 0xa52e64);
    if (ecx != 0) {
        CALL_THIS(0x496670, ecx);
        ecx = GAME_VAR(uint32_t, 0xa52e64);
    }
    if ((int32_t)esi < 0 || (int32_t)esi >= 0x10000) {
        if (ecx != 0) {
            uint32_t r = CALL_THIS(0x496680, ecx);
            if (param_1 == 0) {
                /* CrtFree(NULL) returns early without touching EAX, so the Leave result survives in EAX */
                CALL_CDECL(0x5c50aa, param_1);
                return r;
            }
            return CALL_CDECL(0x5c50aa, param_1);
        }
        if (param_1 == 0) {
            CALL_CDECL(0x5c50aa, param_1);
            return 0;
        }
        return CALL_CDECL(0x5c50aa, param_1);
    }
    int32_t adj = ((int32_t)esi >> 31) & 0xf;
    uint32_t val = (uint32_t)(((int32_t)esi + adj) >> 4);
    uint32_t idx = GAME_VAR(uint32_t, 0xa4ee58);
    ((uint32_t *)0xa4ee5c)[idx] = val;
    idx++;
    GAME_VAR(uint32_t, 0xa4ee58) = idx;
    if (ecx != 0)
        return CALL_THIS(0x496680, ecx);
    return idx;
}
