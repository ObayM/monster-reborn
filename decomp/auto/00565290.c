#include "../decomp.h"

GAME_FN(0x565290, CDECLCALL, void, TimerList_Destroy, (void)) {
    if (TimerList_IsGone & 1) return;
    TimerList_IsGone |= 1;

    uint32_t node, *slot = &node;
    *slot = ADDR(Timer_Set);

    uint32_t p = Timer_SetHead;
    uint32_t first = *(uint32_t *)p;

    CALL(TimerSet_EraseRange, 0xa53718u, (uint32_t)slot, first, p);

    uint32_t p2 = Timer_SetHead;
    CALL(Mem_Free, p2);

    Timer_SetHead = 0;
    Timer_SetCount = 0;

    CALL(CritSec_Enter, (uint32_t)slot);

    uint32_t rc = TimerSet_NilRefs - 1;
    TimerSet_NilRefs = rc;
    if (rc == 0) {
        uint32_t q = TimerSet_Nil;
        CALL(Mem_Free, q);
        TimerSet_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)slot);
}
