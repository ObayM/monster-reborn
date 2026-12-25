#include "../decomp.h"

/* tears down the thread-count map and drops the shared nil node's reference once */
GAME_FN(0x495560, CDECLCALL, void, Com_DestructCounts, (void)) {
    if (Com_LockExitGuard & 2)
        return;
    Com_LockExitGuard |= 2;

    uint32_t map = ADDR(Com_Counts);
    uint32_t end = Com_CountsHead;
    uint32_t begin = *(uint32_t *)end;
    CALL(ComMap_EraseRange, ADDR(Com_Counts), &map, begin, end);

    CALL(Mem_Free, Com_CountsHead);
    Com_CountsHead = 0;
    Com_CountsSize = 0;

    CALL(CritSec_Enter, &map);
    uint32_t users = ComMap_NilUsers - 1;
    ComMap_NilUsers = users;
    if (users == 0) {
        CALL(Mem_Free, ComMap_Nil);
        ComMap_Nil = 0;
    }
    CALL_THIS(AT_CritSec_Leave, &map);
}
