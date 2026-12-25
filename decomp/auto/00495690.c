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
    CALL(Lockable_Enter, ADDR(Com_Lock));
    found = CALL(ComMap_LowerBound, ADDR(Com_Counts), &thread_id);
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
            CALL(ComMap_Erase, ADDR(Com_Counts), &head, node);
        }
        CALL(Lockable_Leave, ADDR(Com_Lock));
    }
}
