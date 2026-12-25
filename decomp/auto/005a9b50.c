#include "../decomp.h"

static void AdvanceState_5a9b50(void) {
    uint32_t s = GAME_VAR(uint16_t, Question_State);
    uint32_t v = (((s & 0xfe00u) + 0x200u) ^ (s & 0x1ffu)) & 0xffffu;
    GAME_VAR(uint16_t, Question_State) = (uint16_t)v;
}

static void AdvanceStateSpecial_5a9b50(void) {
    uint32_t s = GAME_VAR(uint16_t, Question_State);
    uint32_t v = ((~s) & 0x1ffu) ^ ((s & 0xfe00u) - 1u);
    GAME_VAR(uint16_t, Question_State) = (uint16_t)v;
}

GAME_FN(0x5a9b50, CDECLCALL, uint32_t, Ask_OpponentsHandCard, (uint32_t param_1)) {
    uint32_t state = GAME_VAR(uint16_t, Question_State);

    switch (state >> 9) {
    case 0: {
        uint32_t b = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = (((b >> 1) & 3u) >> (param_1 & 31u)) & 1u;
        if (bit == 0u) {
            CALL(Dialog_SetText, 0xf4u);
        }
        AdvanceState_5a9b50();
        return 0;
    }
    case 1: {
        CALL(Player_ChangeFlag, 1u - param_1, 3u, 1u);
        CALL(Player_ChangeFlag, 1u - param_1, 4u, 1u);
        CALL(Hint_WrongTarget);

        uint32_t b = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = (((b >> 1) & 3u) >> (param_1 & 31u)) & 1u;
        if (bit != 0u) {
            uint32_t r = CALL(Cpu_PickOpponentsHandCard, param_1);
            GAME_VAR(uint16_t, Question_Result) = (uint16_t)r;
            AdvanceState_5a9b50();
            return 0;
        }

        uint32_t r = CALL(Pick_ClickedOn, 0x10000u);
        if (r == 0u) {
            if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0u) {
                AdvanceStateSpecial_5a9b50();
            }
            return 0;
        }

        r = CALL(Pick_IsConfirmed);
        if (r != 0u) {
            CALL(Sound_PlayMenu, 1u);
            GAME_VAR(uint16_t, Question_Result) = GAME_VAR(uint16_t, Cursor_Index);
            AdvanceState_5a9b50();
            return 0;
        }
        return 0;
    }
    case 2: {
        uint32_t a1 = (param_1 != 0u) ? 0x8008u : 0x0008u;
        uint32_t a2 = 1u - param_1;
        uint32_t a3 = ((uint32_t)GAME_VAR(uint8_t, Question_Result) << 8) | 0x0bu;
        CALL(Event_Post, a1, a2, a3, 0u);
        AdvanceState_5a9b50();
        return 0;
    }
    case 3: {
        uint32_t r = CALL(Player_HandIsShown, param_1);
        CALL(Player_ChangeFlag, 1u - param_1, 3u, r);
        return 1;
    }
    default:
        return 1;
    }
}
