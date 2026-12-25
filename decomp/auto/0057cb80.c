#include "../types/cursor.h"

/* Skull Archfiend of Lightning: asks whether to pay 500 life points for its effect */
GAME_FN(0x57cb80, CDECLCALL, uint32_t, Cost_SkullArchfiend, (Effect *effect))
{
    uint32_t cost_state = GAME_VAR(uint32_t, ADDR(Ask_CostStep));
    uint32_t step = (cost_state & 0xffffu) >> 8;

    if (step != 0) {
        if (step != 1)
            return 1;
        if (Dialog_Answer == 0)
            return 0xffffffffu;
        CALL(Player_PayLife, (uint32_t)(FIELD(uint8_t, effect, 2) & 1u), 500);
        return 1;
    }

    {
        uint32_t computer_bits = ((uint32_t)Duel_Seats >> 1) & 3u;
        uint32_t player = (uint32_t)(FIELD(uint8_t, effect, 2) & 1u);
        uint32_t is_computer = (uint32_t)(uint16_t)computer_bits >> (player & 31u);
        if ((is_computer & 1u) != 0) {
            Dialog_Answer = 1;
        } else {
            uint32_t card = CALL(Card_FromKind, KIND_SKULL_ARCHFIEND_OF_LIGHTNING);
            uint32_t name = CALL(Card_Name, card);
            CALL(Format_ExpandString, (uint8_t *)guest_frame(), 0xe4, name);
            CALL(Dialog_SetText, (uint8_t *)guest_frame());
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            cost_state = GAME_VAR(uint32_t, ADDR(Ask_CostStep));
        }
        {
            uint32_t new_state = ((cost_state & 0xff00u) + 0x100u) ^ (uint32_t)GAME_VAR(uint8_t, ADDR(Ask_CostStep));
            Ask_CostStep = (uint16_t)new_state;
        }
    }
    return 0;
}
