#include "../decomp.h"

GAME_FN(0x565290, CDECLCALL, void, TimerList_Destroy, (void)) {
    if (TimerList_IsGone & 1) return;
    TimerList_IsGone |= 1;

    uint32_t critsec = ADDR(Timer_Set), *slot = &critsec;

    uint32_t head = Timer_SetHead;
    CALL(TimerSet_EraseRange, ADDR(Timer_Set), (uint32_t)slot, *(uint32_t *)head, head);

    CALL(Mem_Free, Timer_SetHead);
    Timer_SetHead = 0;
    Timer_SetCount = 0;

    CALL(CritSec_Enter, (uint32_t)slot);

    uint32_t refs = TimerSet_NilRefs - 1;
    TimerSet_NilRefs = refs;
    if (refs == 0) {
        CALL(Mem_Free, TimerSet_Nil);
        TimerSet_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)slot);
}
