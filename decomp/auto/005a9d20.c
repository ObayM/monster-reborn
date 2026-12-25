#include "../decomp.h"

/* shifts the 2-bit field from Duel_Seats and tests bit 0 of the low word */
static uint32_t BitTest_5a9d20(uint32_t p) {
    uint32_t v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
    uint32_t ax = (v >> (p & 31)) & 0xffff;
    return ax & 1;
}

/* The Forceful Sentry, Dust Tornado and Major Riot */
GAME_FN(0x5a9d20, CDECLCALL, uint32_t, Ask_HandCard, (uint32_t param_1, uint32_t param_2)) {
    uint32_t old = GAME_VAR(uint32_t, Question_State);
    uint32_t state = (old & 0xffff) >> 9;

    if (state == 0) {
        uint32_t d = old;
        if (!BitTest_5a9d20(param_1)) {
            uint32_t id = CALL(Card_Kind, param_2) & 0xffff;
            if (id == 0x435) {
                CALL(Dialog_SetText, 0x1f);
            } else if (id == 0x446) {
                CALL(Dialog_SetText, 0x2e);
            }
            d = GAME_VAR(uint32_t, Question_State);
        }
        {
            uint32_t w = d & 0xffff;
            uint32_t nw = ((w & 0xfe00) + 0x200) ^ (w & 0x1ff);
            GAME_VAR(uint16_t, Question_Result) = 0;
            GAME_VAR(uint16_t, Question_State) = (uint16_t)nw;
        }
        return 0;
    }
    if (state != 1) return 1;

    {
        uint16_t sel;
        if (BitTest_5a9d20(param_1)) {
            uint32_t a = param_1 & 1;
            uint8_t b = *(uint8_t *)(Player_HandCount + 0xd44 * a);
            sel = (uint16_t)CALL(Rand_Range, (uint32_t)b);
        } else {
            CALL(Hint_WrongTarget);
            if (GAME_VAR(uint32_t, Input_Pressed) & 0x102) {
                uint32_t o = GAME_VAR(uint32_t, Question_State);
                uint32_t e = (o & 0xfe00) - 1;
                uint32_t c = (~o) & 0x1ff;
                GAME_VAR(uint16_t, Question_State) = (uint16_t)(c ^ e);
                return 0;
            }
            if (CALL(Pick_ClickedOn, 1) == 0) return 0;
            sel = GAME_VAR(uint16_t, Cursor_Index);
        }

        GAME_VAR(uint16_t, Question_Result) = sel;
        {
            uint32_t idx = 0x351 * (param_1 & 1) + (uint32_t)sel;
            uint32_t edi = (*(uint32_t *)(Player_Hand + idx * 4)) & 0xfff;
            uint32_t id = CALL(Card_Kind, param_2) & 0xffff;
            if (id == 0x435) {
            } else if (id == 0x446) {
                if (CALL(Card_IsMonster, edi) != 0) return 0;
                if (CALL(Card_IsUnplayable, edi) != 0) return 0;
            } else if (id == 0x47d) {
                if (CALL(Card_IsMonster, edi) == 0) return 0;
                if ((uint16_t)CALL(Card_Level, edi) >= 5) return 0;
                if (CALL(Card_IsSpecialSummonOnly, edi) != 0) return 0;
            } else {
                return 0;
            }
        }

        if (!BitTest_5a9d20(param_1)) {
            if (CALL(Pick_IsConfirmed) == 0) return 0;
        }

        {
            uint32_t p3 = ((uint32_t)GAME_VAR(uint8_t, Question_Result) << 8) | 0xb;
            uint32_t p1 = (param_1 != 0) ? 0x8008 : 8;
            CALL(Event_Post, p1, param_1, p3, 0);
        }
        return 1;
    }
}
