#include "../decomp.h"

/* selects card handler parameters from a global mode and updates the mode state machine */
GAME_FN(0x57d560, CDECLCALL, uint32_t, Card_TestState, (uint16_t *card)) {
    uint32_t d = *(volatile uint8_t *)&GAME_VAR(uint8_t, Duel_Seats);
    uint32_t cl = *(volatile uint8_t *)((uint8_t *)card + 2) & 1;

    if ((((((d >> 1) & 3) >> (cl & 31)) & 1) != 0)) {
        uint32_t outer = 0;
        do {
            uint32_t bit = *(volatile uint8_t *)((uint8_t *)card + 2) & 1;
            uint32_t cx = bit ^ outer;
            uint32_t inner = 0;
            do {
                if (CALL(Effect_IsTarget, card, cx, inner) != 0) {
                    CALL(Place_Tribute, cx, inner);
                    return 1;
                }
                inner++;
            } while ((int32_t)inner < 5);
            outer++;
        } while ((int32_t)outer < 2);
        return 0;
    }

    {
        uint32_t raw = *(volatile uint32_t *)&GAME_VAR(uint32_t, Ask_CostStep);
        uint32_t u = (raw & 0xffff) >> 8;

        if (u == 0) {
            CALL(Dialog_SetText, 0x11);
            raw = *(volatile uint32_t *)&GAME_VAR(uint32_t, Ask_CostStep);
            {
                uint32_t eax = (raw & 0xff00) + 0x100;
                uint32_t ecx = raw & 0xff;
                eax ^= ecx;
                *(volatile uint16_t *)&GAME_VAR(uint16_t, Ask_CostStep) = (uint16_t)eax;
            }
            return 0;
        }

        if (u == 1) {
            if (CALL(Pick_ClickedOn, 0xf000f0) != 0) {
                uint32_t edx = *(volatile uint32_t *)&GAME_VAR(uint32_t, Cursor_Place);
                uint32_t eax = *(volatile uint32_t *)&GAME_VAR(uint32_t, Cursor_Index);
                uint32_t esi = *(volatile uint32_t *)&GAME_VAR(uint32_t, Cursor_Player);
                uint32_t edi = eax + edx;
                if (CALL(Effect_IsTarget, card, esi, edi) != 0) {
                    if (CALL(Pick_IsConfirmed) != 0) {
                        CALL(Place_Tribute, esi, edi);
                        return 1;
                    }
                }
            }
            if ((*(volatile uint32_t *)&GAME_VAR(uint32_t, Input_Pressed) & 0x102) != 0) {
                raw = *(volatile uint32_t *)&GAME_VAR(uint32_t, Ask_CostStep);
                {
                    uint32_t ecx = (~(raw & 0xff)) & 0xff;
                    uint32_t edx = (raw & 0xff00) - 1;
                    *(volatile uint16_t *)&GAME_VAR(uint16_t, Ask_CostStep) = (uint16_t)(ecx ^ edx);
                }
            }
        }
    }

    return 0;
}
