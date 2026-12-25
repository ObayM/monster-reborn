#include "../decomp.h"

GAME_FN(0x57da50, CDECLCALL, uint32_t, Cost_TypeZeroMagicCrusher, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = ((uint32_t)GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) >> 8) & 0xffu;

    if (sel == 0) {
        if ((FIELD(volatile uint16_t, (void *)param_1, 2) & 0x3000u) == 0x1000u) {
            GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) = 1;
        } else {
            uint32_t r = CALL(CanUse_TypeZeroMagicCrusher, param_1, param_2, 0);
            if (r == 2 &&
                (((((((uint32_t)GAME_VAR(volatile uint8_t, ADDR(Duel_Seats))) >> 1) & 3u) >>
                   (FIELD(volatile uint8_t, (void *)param_1, 2) & 1u)) & 1u) == 0)) {
                CALL(Dialog_SetText, 0x10e);
                CALL(Dialog_SetKind, 1, 0);
            } else {
                GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) = 0;
            }
        }
        {
            uint32_t cur = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
            uint32_t nxt = ((cur & 0xff00u) + 0x100u) ^ (cur & 0xffu);
            GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)nxt;
        }
        return 0;
    }

    if (sel == 1) {
        uint16_t v = GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer));
        FIELD(volatile uint16_t, (void *)param_1, 6) = v;
        if (GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) == 0)
            return 1;
        CALL(Dialog_SetText, 0x14);
        {
            uint32_t cur = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
            uint32_t nxt = ((cur & 0xff00u) + 0x100u) ^ (cur & 0xffu);
            GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)nxt;
        }
        return 0;
    }

    if (sel == 2) {
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 1) != 0) {
            uint32_t esi = GAME_VAR(volatile uint32_t, ADDR(Cursor_Player));
            uint32_t edi = GAME_VAR(volatile uint32_t, ADDR(Cursor_Index));
            uint32_t bit = esi & 1u;
            uint32_t idx = edi + 849u * bit;
            uint16_t raw = FIELD(volatile uint16_t, (void *)ADDR(Player_Hand), 4u * idx);
            uint32_t b = CALL(Card_Type, ((uint32_t)raw) & 0xfffu);
            if ((uint16_t)b == 0x16 && CALL(Pick_IsConfirmed) != 0) {
                CALL(Hand_Use, esi, edi);
                return 1;
            }
        }
        if ((GAME_VAR(volatile uint32_t, ADDR(Input_Pressed)) & 0x102u) != 0) {
            uint32_t cur = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
            uint32_t ecx = (~cur) & 0xffu;
            uint32_t edx = (cur & 0xff00u) - 1u;
            GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)(ecx ^ edx);
        }
        return 0;
    }

    return 0;
}
