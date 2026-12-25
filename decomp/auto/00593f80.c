#include "../decomp.h"

/* Handles mode-driven card/hand selection and advances a small state machine; returns 1 when blocked/looped or 0 after state progress */
typedef struct Card593f80 {
    uint16_t field_00; /* 0x00 */
    uint8_t  field_02; /* 0x02 */
    uint8_t  field_03; /* 0x03 */
    uint16_t flags;    /* 0x04 */
} Card593f80;
_Static_assert(offsetof(Card593f80, field_02) == 2 && offsetof(Card593f80, flags) == 4, "Card593f80");

static void state_inc_593f80(void) {
    uint8_t a = GAME_VAR(uint8_t, Ask_TargetStep);
    uint8_t d = (uint8_t)((uint8_t)(a + 1) ^ a);
    GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(a ^ d);
}

GAME_FN(0x593f80, CDECLCALL, uint32_t, Ask_TigerDragon, (Card593f80 *card, uint32_t param)) {
    uint32_t v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
    if ((v >> (card->field_02 & 1u)) & 1u) {
        uint32_t count = 0;
        uint32_t outer = 0;
        card->flags = (uint16_t)(card->flags & 0x1fffu);
        do {
            uint32_t suit;
            uint32_t rank;
            if (outer == 0)
                suit = 1u - (uint32_t)(card->field_02 & 1u);
            else
                suit = (uint32_t)(card->field_02 & 1u);
            rank = 5;
            do {
                if (CALL(Effect_IsTarget, (uint16_t *)card, suit, rank) != 0) {
                    CALL(Effect_AddTarget, (uint16_t *)card, suit, rank);
                    count++;
                    if (count == 2)
                        return 1;
                }
                rank++;
            } while (rank <= 10);
            outer++;
        } while (outer < 2);
        return 1;
    }
    {
        uint8_t state = GAME_VAR(uint8_t, Ask_TargetStep);
        if (state == 0) {
            uint32_t r;
            card->flags = (uint16_t)(card->flags & 0x1fffu);
            r = CALL(CanUse_TigerDragon, card, param, 0);
            if (r == 0)
                return 1;
            {
                uint8_t *buf = (uint8_t *)guest_frame() + 0x14;
                CALL(Format_PercentD, buf, 0x71, 2);
                CALL(Dialog_SetText, buf);
            }
            state_inc_593f80();
            return 0;
        }
        if (state == 1) {
            if (GAME_VAR(uint32_t, Input_Pressed) & 0x102u) {
                uint8_t d = (uint8_t)((uint8_t)(state - 1) ^ state);
                GAME_VAR(uint8_t, Ask_TargetStep) = (uint8_t)(state ^ d);
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn, 0x20002) == 0)
                return 0;
            {
                uint32_t edi = GAME_VAR(uint32_t, Cursor_Player);
                uint32_t ebx = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
                if (CALL(Effect_IsTarget, (uint16_t *)card, edi, ebx) == 0)
                    return 0;
                if (CALL(Ask_ConfirmTarget, (uint16_t *)card, edi, ebx) == 0)
                    return 0;
            }
            state_inc_593f80();
            return 0;
        }
        if (state == 2) {
            if (GAME_VAR(uint32_t, Input_Pressed) & 0x102u)
                return 0;
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn, 0x20002) == 0)
                return 0;
            {
                uint32_t sum = GAME_VAR(uint32_t, Cursor_Place) + GAME_VAR(uint32_t, Cursor_Index);
                uint32_t ebx = GAME_VAR(uint32_t, Cursor_Player);
                uint32_t r = CALL(Effect_GetTarget, (uint8_t *)card, 0);
                uint32_t expect = ((sum & 0xffu) << 8) | (ebx & 0xffu);
                if (r == expect)
                    return 0;
                if (CALL(Effect_IsTarget, (uint16_t *)card, ebx, sum) == 0)
                    return 0;
                r = CALL(Ask_ConfirmTarget, (uint16_t *)card, ebx, sum);
                if (r != 0)
                    state_inc_593f80();
            }
            return 0;
        }
        return 1;
    }
}
