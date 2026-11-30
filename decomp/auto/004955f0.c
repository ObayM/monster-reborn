#include "../decomp.h"

/* per-thread COM init: bump the thread's refcount in a map under a lock, call CoInitialize on first use; returns 1 if CoInitialize failed */
GAME_FN(0x4955f0, CDECLCALL, uint32_t, Com_InitThread_4955f0, (void)) {
    uint32_t tid;
    uint32_t it[2];
    uint32_t pair[2];
    uint32_t out[2];
    int32_t *p;
    int32_t node;
    uint32_t prev;

    tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL_THIS(0x496670, 0x5f34f8);
    p = (int32_t *)CALL_THIS(0x495f70, 0x5f34e0, (uint32_t)it, (uint32_t)&tid);
    node = *p;
    if (node == GAME_VAR(int32_t, 0x5f34e4)) {
        prev = 0;
        pair[0] = tid;
        pair[1] = 1;
        CALL_THIS(0x4957f0, 0x5f34e0, (uint32_t)out, (uint32_t)pair);
    } else {
        prev = FIELD(uint32_t, node, 0x10);
        FIELD(uint32_t, node, 0x10) = prev + 1;
    }
    CALL_THIS(0x496680, 0x5f34f8);
    if (prev == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da33c), 0) != 0) {
            return 1;
        }
    }
    return 0;
}
