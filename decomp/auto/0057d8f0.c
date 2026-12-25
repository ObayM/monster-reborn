#include "../decomp.h"

/* Resolves a card action using global state and card flags, dispatching handlers */
GAME_FN(0x57d8f0, CDECLCALL, uint32_t, sub_57d8f0, (uint16_t *card)) {
    uint32_t state = (uint32_t)GAME_VAR(uint16_t, Ask_CostStep) >> 8;

    if (state == 0) {
        uint32_t flags = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
        uint32_t sel = ((uint32_t)((volatile uint8_t *)card)[2]) & 1;

        if ((flags >> (sel & 31)) & 1) {
            uint32_t outer;
            for (outer = 0; outer < 2; outer++) {
                uint32_t p2 = (((uint32_t)((volatile uint8_t *)card)[2]) & 1) ^
                              (outer == 0 ? 1u : 0u);
                uint32_t p3;
                for (p3 = 0; p3 <= 4; p3++) {
                    if (CALL(Effect_IsTarget, card, p2, p3) != 0) {
                        CALL(Place_Tribute, p2, p3);
                        return 1;
                    }
                }
            }
            return 1;
        }

        {
            uint8_t buf[0x200] = {0};
            uint32_t v = CALL(Card_FromKind, 0x39);
            v = CALL(Card_Name, v);
            CALL(Format_ExpandString, buf, 0x13, v);
            CALL(Dialog_SetText, buf);
            {
                uint16_t old = GAME_VAR(uint16_t, Ask_CostStep);
                uint32_t next = ((old & 0xff00u) + 0x100u) ^ (old & 0xffu);
                GAME_VAR(uint16_t, Ask_CostStep) = (uint16_t)next;
            }
        }
        return 0;
    } else if (state == 1) {
        if (CALL(Pick_ClickedOn, 0xe000e0) != 0) {
            uint32_t esi = GAME_VAR(uint32_t, Cursor_Player);
            uint32_t edi = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
            if (CALL(Effect_IsTarget, card, esi, edi) != 0) {
                if (CALL(Pick_IsConfirmed) != 0) {
                    CALL(Place_Tribute, esi, edi);
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}
