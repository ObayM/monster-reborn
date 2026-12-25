#include "../decomp.h"

/* tears down a static tree and releases its associated refcounted object once */
GAME_FN(0x495560, CDECLCALL, void, Com_DestructCounts, (void)) {
    uint8_t flag;
    uint32_t local;
    uint32_t node;
    uint32_t first;
    uint32_t ref;

    flag = Com_LockExitGuard;
    if ((flag & 2) != 0)
        return;
    Com_LockExitGuard = (uint8_t)(flag | 2);

    local = ADDR(Com_Counts);
    node = Com_CountsHead;
    first = *(uint32_t *)(uintptr_t)node;

    CALL(ComMap_EraseRange, 0x5f34e0, &local, first, node);

    CALL(Mem_Free, Com_CountsHead);

    Com_CountsHead = 0;
    Com_CountsSize = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&local);

    ref = ComMap_NilUsers - 1;
    ComMap_NilUsers = ref;
    if (ref == 0) {
        CALL(Mem_Free, ComMap_Nil);
        ComMap_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)(uintptr_t)&local);
}
