#include "../decomp.h"

/* two-phase state machine: phase 0 validates/initialises a target then advances state;
   phase 1 tries to locate/match it and rolls state back when the game wants a retry */
GAME_FN(0x593440, CDECLCALL, uint32_t, sub_593440, (uint32_t param1, uint32_t param2)) {
    uint8_t state = GAME_VAR(uint8_t, Ask_TargetStep);

    if (state == 0) {
        uint16_t *flags = (uint16_t *)((uint8_t *)(uintptr_t)param1 + 4);
        *flags = (uint16_t)(*flags & 0x1fff);
        if (CALL(Effect_CountTargets, param1) == 0)
            return 1;
        CALL(Card_ShowMessage, param1, param2);
        state = GAME_VAR(uint8_t, Ask_TargetStep);
        uint8_t cl = (uint8_t)((uint8_t)(state + 1) ^ state);
        GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)cl;
        return 0;
    }

    if (state != 1)
        return 1;

    CALL(Hint_WrongTarget);
    if (CALL(Cursor_IsOnCard) != 0) {
        uint32_t idx = GAME_VAR(uint32_t, Cursor_Place);
        if ((int32_t)idx <= 0xa) {
            uint32_t base = GAME_VAR(uint32_t, Cursor_Index);
            uint32_t esi = GAME_VAR(uint32_t, Cursor_Player);
            uint32_t edi = base + idx;
            if (CALL(Effect_IsTarget, param1, esi, edi) != 0) {
                if (CALL(sub_592b00, param1, esi, edi) != 0)
                    return 1;
            }
        }
    }

    if (GAME_VAR(uint32_t, Input_Pressed) & 0x102) {
        state = GAME_VAR(uint8_t, Ask_TargetStep);
        uint8_t dl = (uint8_t)((uint8_t)(state - 1) ^ state);
        GAME_VAR(uint16_t, Ask_TargetStep) ^= (uint16_t)dl;
    }
    return 0;
}
