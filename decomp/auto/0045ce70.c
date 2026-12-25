#include "../decomp.h"

/* one-shot guarded cleanup of the global tree and its refcounted resource */
GAME_FN(0x45ce70, CDECLCALL, void, ScreenObject_DestructSet, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f3310);
    if ((guard & 1) != 0) {
        return;
    }
    GAME_VAR(uint8_t, 0x5f3310) = (uint8_t)(guard | 1);

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(ScreenObject_Set);

    uint32_t p = ScreenObject_SetHead;
    uint32_t value = *(uint32_t *)p;
    CALL(ObjectSet_EraseRange, (uint32_t *)0x005f3318, slot, value, p);

    p = ScreenObject_SetHead;
    CALL(Mem_Free, p);

    ScreenObject_SetHead = 0;
    ScreenObject_Count = 0;
    CALL(CritSec_Enter, slot);

    uint32_t count = ObjectSet_NilUsers - 1u;
    ObjectSet_NilUsers = count;
    if (count == 0) {
        uint32_t resource = ObjectSet_Nil;
        CALL(Mem_Free, resource);
        ObjectSet_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, slot);
}
