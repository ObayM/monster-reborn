#include "../decomp.h"

/* per-thread COM init: bump the thread's refcount in a map under a lock, call CoInitialize on first use; returns 1 if it failed */
GAME_FN(0x4955f0, CDECLCALL, uint32_t, Com_InitThread, (void)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(Com_Lock));

    uint32_t iterator[2];
    uint32_t *slot = (uint32_t *)CALL(ComMap_Find, ADDR(Com_Counts), iterator, &tid);
    uint32_t node = *slot;
    uint32_t previous;
    if (node == Com_CountsHead) {
        previous = 0;
        uint32_t pair[2];
        pair[0] = tid;
        pair[1] = 1;
        uint32_t inserted[2];
        CALL(ComMap_Insert, ADDR(Com_Counts), inserted, pair);
    } else {
        previous = FIELD(uint32_t, node, 0x10);
        FIELD(uint32_t, node, 0x10) = previous + 1;
    }
    CALL(Lockable_Leave, ADDR(Com_Lock));

    if (previous != 0)
        return 0;
    if (WIN32(CoInitialize, 0) != 0)
        return 1;
    return 0;
}
