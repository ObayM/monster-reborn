#include "../decomp.h"

static uint16_t state_advance_5a9500(uint16_t w) {
    return (uint16_t)((((uint32_t)w & 0xfe00u) + 0x200u) ^ ((uint32_t)w & 0x1ffu));
}

static uint16_t state_backward_5a9500(uint16_t w) {
    uint32_t inv = (~(uint32_t)w) & 0x1ffu;
    uint32_t hi = ((uint32_t)w & 0xfe00u) - 1u;
    return (uint16_t)(inv ^ hi);
}

GAME_FN(0x5a9500, CDECLCALL, uint32_t, Ask_Tribute, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint16_t w = GAME_VAR(uint16_t, Question_State);
    uint32_t state = ((uint32_t)w) >> 9;

    switch (state) {
    case 0:
        if (CALL(Field_CountTributes, param_1, param_2) == 0) {
            return 1;
        }
        {
            uint32_t old = GAME_VAR(uint32_t, Discard_Left);
            GAME_VAR(uint32_t, Discard_Left) = old ^ ((old ^ param_3) & 0xffu);
        }
        w = GAME_VAR(uint16_t, Question_State);
        GAME_VAR(uint16_t, Question_State) = state_advance_5a9500(w);
        return 0;

    case 1:
        {
            uint32_t v = (((uint32_t)GAME_VAR(uint8_t, Duel_Seats)) >> 1) & 3u;
            uint32_t shifted = v >> (param_1 & 0x1fu);
            if ((shifted & 1u) == 0) {
                CALL(Dialog_SetText, 0xecu);
            }
        }
        w = GAME_VAR(uint16_t, Question_State);
        GAME_VAR(uint16_t, Question_State) = state_advance_5a9500(w);
        return 0;

    case 2:
        {
            uint32_t v = (((uint32_t)GAME_VAR(uint8_t, Duel_Seats)) >> 1) & 3u;
            uint32_t shifted = v >> (param_1 & 0x1fu);
            if (shifted & 1u) {
                uint32_t r = CALL(Cpu_PickTribute, param_1, param_2, 0);
                GAME_VAR(uint16_t, Question_Result) = (uint16_t)r;
                w = GAME_VAR(uint16_t, Question_State);
                GAME_VAR(uint16_t, Question_State) = state_advance_5a9500(w);
                return 0;
            }
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xf000f0u) != 0) {
            uint32_t b = GAME_VAR(uint32_t, Cursor_Place);
            uint32_t c = GAME_VAR(uint32_t, Cursor_Index);
            uint32_t a = GAME_VAR(uint32_t, Cursor_Player);
            uint32_t sum = c + b;
            uint32_t r = CALL(Place_CanTribute, param_1, a, sum);
            if (r != 0) {
                uint32_t lowb = sum & 0xffu;
                uint32_t combined = (lowb << 8) | (a & 0xffu);
                if (combined != param_2) {
                    if (CALL(Pick_IsConfirmed) != 0) {
                        GAME_VAR(uint16_t, Question_Result) = (uint16_t)combined;
                        w = GAME_VAR(uint16_t, Question_State);
                        GAME_VAR(uint16_t, Question_State) = state_advance_5a9500(w);
                    }
                }
            }
        }
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0) {
            w = GAME_VAR(uint16_t, Question_State);
            GAME_VAR(uint16_t, Question_State) = state_backward_5a9500(w);
        }
        return 0;

    case 3:
        if (param_3 != 0) {
            uint32_t lo = GAME_VAR(uint8_t, Question_Result);
            uint32_t hi = GAME_VAR(uint8_t, 0xa57823);
            CALL(Place_Tribute, lo, hi);
        }
        {
            uint32_t old = GAME_VAR(uint32_t, Discard_Left);
            if ((old & 0xffu) <= 1u) {
                return 1;
            }
            GAME_VAR(uint32_t, Discard_Left) = old ^ (((old - 1u) ^ old) & 0xffu);
        }
        w = GAME_VAR(uint16_t, Question_State);
        GAME_VAR(uint16_t, Question_State) = state_backward_5a9500(w);
        return 0;

    default:
        return 0;
    }
}
