#include "../decomp.h"

/* runs the card state-machine action for the current global state; returns 1 when handled/successful */
GAME_FN(0x597270, CDECLCALL, uint32_t, Card_RunStateAction, (uint16_t *card, uint32_t param_2)) {
    int32_t outer, inner;
    uint32_t done, sel, r, u, sum, v, expected;

    if (((((GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3) >> (FIELD(uint8_t, card, 2) & 1)) & 1) != 0) {
        done = 0;
        FIELD(uint16_t, card, 4) &= 0x1fff;
        for (outer = 0; outer < 2; outer++) {
            if (outer == 0)
                sel = 1 - (FIELD(uint8_t, card, 2) & 1);
            else
                sel = FIELD(uint8_t, card, 2) & 1;
            for (inner = 5; inner <= 10; inner++) {
                if (CALL(Effect_IsTarget, card, sel, (uint32_t)inner) != 0) {
                    CALL(sub_592b00, card, sel, (uint32_t)inner);
                    done++;
                    if (done == 2)
                        return 1;
                }
            }
        }
        return 1;
    }

    switch (GAME_VAR(uint8_t, Ask_TargetStep)) {
    case 0: {
        uint8_t buf[256];
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (CALL(CanUse_TornadoBird, card, param_2, 0) == 0)
            return 1;
        CALL(Format_PercentD, buf, 0xa1, 2);
        CALL(Dialog_SetText, buf);
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
        return 0;
    }
    case 1:
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102) == 0) {
            CALL(Hint_WrongTarget);
            r = CALL(Pick_ClickedOn, 0xe000e);
            u = GAME_VAR(uint32_t, Cursor_Player);
            if (r == 0)
                return 0;
            sum = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
            if (CALL(Effect_IsTarget, card, GAME_VAR(uint32_t, Cursor_Player), sum) == 0)
                return 0;
            if (CALL(sub_592b00, card, u, sum) == 0)
                return 0;
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
        } else {
            GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) - 1);
        }
        return 0;
    case 2:
        GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1);
        return 0;
    case 3:
        if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102) == 0) {
            CALL(Hint_WrongTarget);
            r = CALL(Pick_ClickedOn, 0xe000e);
            u = GAME_VAR(uint32_t, Cursor_Player);
            if (r != 0) {
                sum = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
                v = CALL(Effect_GetTarget, card, 0);
                expected = ((sum & 0xff) << 8) | (u & 0xff);
                if (v != expected) {
                    if (CALL(Effect_IsTarget, card, u, sum) != 0) {
                        if (CALL(sub_592b00, card, u, sum) != 0)
                            return 1;
                    }
                }
            }
        }
        return 0;
    }
    return 0;
}
