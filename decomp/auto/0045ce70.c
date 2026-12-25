#include "../decomp.h"

/* one-shot guarded cleanup of the global tree and its refcounted resource */
GAME_FN(0x45ce70, CDECLCALL, void, CleanupTreeGlobal_45ce70, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f3310);
    if ((guard & 1) != 0) {
        return;
    }
    GAME_VAR(uint8_t, 0x5f3310) = (uint8_t)(guard | 1);

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = 0x005f3318u;

    uint32_t p = GAME_VAR(uint32_t, 0x5f331c);
    uint32_t value = *(uint32_t *)p;
    CALL(Tree_EraseRange_45d620, (uint32_t *)0x005f3318, slot, value, p);

    p = GAME_VAR(uint32_t, 0x5f331c);
    CALL(sub_54a2d0, p);

    GAME_VAR(uint32_t, 0x5f331c) = 0;
    GAME_VAR(uint32_t, 0x5f3324) = 0;
    CALL(CritSec_Enter, slot);

    uint32_t count = GAME_VAR(uint32_t, 0x5f333c) - 1u;
    GAME_VAR(uint32_t, 0x5f333c) = count;
    if (count == 0) {
        uint32_t resource = GAME_VAR(uint32_t, 0x5f3338);
        CALL(sub_54a2d0, resource);
        GAME_VAR(uint32_t, 0x5f3338) = 0;
    }

    CALL_THIS(AT_sub_5c1ec9, slot);
}
