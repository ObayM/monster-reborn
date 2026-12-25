#include "../decomp.h"

/* one-shot teardown of the global container at ObjectList_Set, guarded by a flag byte */
GAME_FN(0x45d2c0, CDECLCALL, void, ObjectList_DestructSet, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f32f8);
    if ((guard & 1) != 0) return;
    GAME_VAR(uint8_t, 0x5f32f8) = (uint8_t)(guard | 1);

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(ObjectList_Set);

    uint32_t obj = ObjectList_SetHead;
    uint32_t first = *(uint32_t *)obj;
    CALL(DwordMap_EraseRange, 0x5f3328u, slot, first, obj);

    obj = ObjectList_SetHead;
    CALL(Mem_Free, obj);

    ObjectList_SetHead = 0;
    ObjectList_Count = 0;

    CALL(CritSec_Enter, (uint32_t)slot);

    uint32_t count = ObjectList_NilUsers - 1;
    ObjectList_NilUsers = count;
    if (count == 0) {
        uint32_t p = DwordMap_Nil;
        CALL(Mem_Free, p);
        DwordMap_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)slot);
}
