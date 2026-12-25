#include "../decomp.h"

/* operator delete */
GAME_FN(0x54a2d0, CDECLCALL, void, Mem_Free, (uint32_t param_1)) {
    uint32_t esi = param_1 - Mem_Pool;
    uint32_t ecx = Mem_LockPointer;
    if (ecx != 0) {
        CALL(Lockable_Enter, ecx);
        ecx = Mem_LockPointer;
    }
    if ((int32_t)esi < 0 || (int32_t)esi >= 0x10000) {
        if (ecx != 0)
            CALL(Lockable_Leave, ecx);
        CALL(Crt_Free, param_1);
        return;
    }
    int32_t adj = ((int32_t)esi >> 31) & 0xf;
    uint32_t val = (uint32_t)(((int32_t)esi + adj) >> 4);
    uint32_t idx = Mem_FreeCount;
    ((uint32_t *)0xa4ee5c)[idx] = val;
    idx++;
    Mem_FreeCount = idx;
    if (ecx != 0)
        CALL(Lockable_Leave, ecx);
}
