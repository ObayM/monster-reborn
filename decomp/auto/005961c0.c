#include "../decomp.h"

/* 592a90 / 592b00 on two of the monsters 59dc50 allows: picked at once for the computer, asked for one after the other
 * from the player. The step is the low byte of a55c8e; returns 1 when done */
GAME_FN(0x5961c0, CDECLCALL, uint32_t, Effect_5961c0, (uint8_t *card)) {
#define STEP GAME_VAR(uint16_t, Ask_TargetStep)
#define SET_STEP(to) (STEP ^= ((to) ^ STEP) & 0xff)
    uint32_t player, place;
    switch (GAME_VAR(uint8_t, Ask_TargetStep)) {
    case 0: {
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (CALL(SumTwoCountsGE2_581de0, card, 0, 0) == 0) return 1;
        uint32_t me = FIELD(uint16_t, card, 2) & 1;
        if (GAME_VAR(uint8_t, Duel_Seats) >> 1 & 3 & 1 << me) {
            uint32_t picked = 0;
            player = me ^ 1;
            for (int side = 0; side < 2; side++, player ^= 1)
                for (place = 0; (int)place <= 4; place++) {
                    if (CALL(Effect_IsTarget, card, player, place) == 0) continue;
                    CALL(Effect_AddTarget, card, player, place);
                    if (++picked >= 2) return 1;
                }
            return 1;
        }
        CALL(Dialog_SetText, 0x92);
        SET_STEP(STEP + 1);
        return 0;
    }
    case 1:
        if (GAME_VAR(uint32_t, Input_Pressed) & 0x102) {
            SET_STEP(STEP - 1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0;
        player = GAME_VAR(uint32_t, Cursor_Player);
        place = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        if (CALL(Effect_IsTarget, card, player, place) != 0 && CALL(sub_592b00, card, player, place) != 0) SET_STEP(STEP + 1);
        return 0;
    case 2:
        CALL(Dialog_SetText, 0x93);
        SET_STEP(STEP + 1);
        return 0;
    case 3:
        if (GAME_VAR(uint32_t, Input_Pressed) & 0x102) {
            SET_STEP(STEP - 1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0;
        player = GAME_VAR(uint32_t, Cursor_Player);
        place = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        if (CALL(Effect_GetTarget, card, 0) == ((place & 0xff) << 8 | (player & 0xff))) return 0;
        if (CALL(Effect_IsTarget, card, player, place) == 0) return 0;
        return CALL(sub_592b00, card, player, place) != 0;
    }
    return 1;
}
