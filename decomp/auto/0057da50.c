#include "../types/cursor.h"

/* Magic Crusher's cost: ask whether to use the effect, then which Spell Card to discard */
GAME_FN(0x57da50, CDECLCALL, uint32_t, Cost_TypeZeroMagicCrusher, (Effect *effect, uint32_t cause)) {
    uint32_t step = ((uint32_t)GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) >> 8) & 0xff;

    if (step == 0) {
        if ((effect->from & 0x3000) == 0x1000) {
            GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) = 1;
        } else if (CALL(CanUse_TypeZeroMagicCrusher, effect, cause, 0) == 2
                   && !((((uint32_t)GAME_VAR(volatile uint8_t, ADDR(Duel_Seats)) >> 1 & 3) >> effect->player) & 1)) {
            CALL(Dialog_SetText, 0x10e);     /* "Use the effect now?" */
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        } else {
            GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) = 0;
        }
        uint32_t word = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
        uint32_t next = ((word & 0xff00) + 0x100) ^ (word & 0xff);
        GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)next;
        return 0;
    }

    if (step == 1) {
        uint16_t answer = GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer));
        effect->targets[0] = answer;
        if (GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) == 0)
            return 1;
        CALL(Dialog_SetText, 0x14);      /* pick a Spell Card to discard */
        uint32_t word = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
        uint32_t next = ((word & 0xff00) + 0x100) ^ (word & 0xff);
        GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)next;
        return 0;
    }

    if (step == 2) {
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, PICK_HAND) != 0) {
            uint32_t player = GAME_VAR(volatile uint32_t, ADDR(Cursor_Player));
            uint32_t index = GAME_VAR(volatile uint32_t, ADDR(Cursor_Index));
            uint32_t slot = index + 849 * (player & 1);     /* the hands of the two players lie 849 words apart */
            uint16_t card_word = FIELD(volatile uint16_t, (void *)ADDR(Player_Hand), 4 * slot);
            uint32_t card_type = CALL(Card_Type, card_word & 0xfff);
            if ((uint16_t)card_type == TYPE_SPELL && CALL(Pick_IsConfirmed) != 0) {
                CALL(Hand_Use, player, index);
                return 1;
            }
        }
        if ((GAME_VAR(volatile uint32_t, ADDR(Input_Pressed)) & INPUT_CANCEL) != 0) {
            uint32_t word = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
            uint32_t next = (~word & 0xff) ^ ((word & 0xff00) - 1);
            GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)next;
        }
        return 0;
    }

    return 0;
}
