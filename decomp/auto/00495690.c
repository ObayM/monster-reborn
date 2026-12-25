#include "../decomp.h"

/* drops the current thread's COM init refcount; on reaching zero calls CoUninitialize and erases the entry */
GAME_FN(0x495690, CDECLCALL, void, Com_ReleaseThread, (void)) {
    uint32_t tid;
    uint32_t local_8;
    uint32_t local_4;
    uint32_t end;
    uint32_t *p;
    uint32_t node;
    int32_t cnt;

    tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, 0x5f34f8);
    local_8 = CALL(ComMap_LowerBound, 0x5f34e0, &tid);
    end = Com_CountsHead;
    if (local_8 == end || tid < FIELD(uint32_t, local_8, 0xc)) {
        local_4 = end;
        p = &local_4;
    } else {
        p = &local_8;
    }
    node = *p;
    if (node != end) {
        cnt = FIELD(int32_t, node, 0x10) - 1;
        FIELD(int32_t, node, 0x10) = cnt;
        if (cnt == 0) {
            WIN32(CoUninitialize);
            CALL(ComMap_Erase, 0x5f34e0, &local_4, node);
        }
        CALL(Lockable_Leave, 0x5f34f8);
    }
}
