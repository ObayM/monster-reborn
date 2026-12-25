#include "../decomp.h"

/* one-shot guarded cleanup of the global screen object set and its nil node */
GAME_FN(0x45ce70, CDECLCALL, void, ScreenObject_DestructSet, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f3310);
    if (guard & 1) return;
    GAME_VAR(uint8_t, 0x5f3310) = guard | 1;

    /* the set's address sits on the original's stack frame, CritSec_Enter and Leave take it from there */
    uint32_t *set = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *set = ADDR(ScreenObject_Set);

    uint32_t head = ScreenObject_SetHead;
    CALL(ObjectSet_EraseRange, ADDR(ScreenObject_Set), set, *(uint32_t *)head, head);
    CALL(Mem_Free, ScreenObject_SetHead);
    ScreenObject_SetHead = 0;
    ScreenObject_Count = 0;
    CALL(CritSec_Enter, set);

    uint32_t users = ObjectSet_NilUsers - 1;
    ObjectSet_NilUsers = users;
    if (users == 0) {
        CALL(Mem_Free, ObjectSet_Nil);
        ObjectSet_Nil = 0;
    }
    CALL_THIS(AT_CritSec_Leave, set);
}
