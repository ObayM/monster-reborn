#include "../decomp.h"

/* one-shot teardown of the global container at ObjectList_Set, guarded by a flag byte */
GAME_FN(0x45d2c0, CDECLCALL, void, ObjectList_DestructSet, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f32f8);
    if (guard & 1) return;
    GAME_VAR(uint8_t, 0x5f32f8) = guard | 1;

    /* the critical section lives in front of the global, so its address goes on the frame for Leave */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(ObjectList_Set);

    uint32_t node = ObjectList_SetHead;
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), slot, *(uint32_t *)node, node);

    node = ObjectList_SetHead;
    CALL(Mem_Free, node);
    ObjectList_SetHead = 0;
    ObjectList_Count = 0;

    CALL(CritSec_Enter, slot);
    if (--ObjectList_NilUsers == 0) {
        CALL(Mem_Free, DwordMap_Nil);
        DwordMap_Nil = 0;
    }
    CALL_THIS(AT_CritSec_Leave, slot);
}
