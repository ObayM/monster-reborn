#include "../decomp.h"

/* drops the current thread's COM init refcount; on reaching zero calls CoUninitialize and erases the entry */
GAME_FN(0x495690, CDECLCALL, void, Com_ReleaseThread, (void)) {
    uint32_t thread_id;
    uint32_t found;
    uint32_t head;
    uint32_t end;
    uint32_t *link;
    uint32_t node;
    int32_t count;

    thread_id = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, 0x5f34f8);
    found = CALL(ComMap_LowerBound, 0x5f34e0, &thread_id);
    end = Com_CountsHead;
    if (found == end || thread_id < FIELD(uint32_t, found, 0xc)) {
        head = end;
        link = &head;
    } else {
        link = &found;
    }
    node = *link;
    if (node != end) {
        count = FIELD(int32_t, node, 0x10) - 1;
        FIELD(int32_t, node, 0x10) = count;
        if (count == 0) {
            WIN32(CoUninitialize);
            CALL(ComMap_Erase, 0x5f34e0, &head, node);
        }
        CALL(Lockable_Leave, 0x5f34f8);
    }
}
