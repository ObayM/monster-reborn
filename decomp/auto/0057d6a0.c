#include "../types/cursor.h"

/* Ultimate Offering: ask whether to use the effect now, then pay the life points for it */
GAME_FN(0x57d6a0, CDECLCALL, uint32_t, Cost_UltimateOffering, (Effect *effect, uint32_t unused)) {
    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        if (effect->part != 0) {
            Dialog_Answer = 1;
        } else if (CALL(CanUse_UltimateOffering, effect, unused, 0) != 2) {
            Dialog_Answer = 0;
        } else {
            uint8_t seats = GAME_VAR(uint8_t, ADDR(Duel_Seats));
            if (((seats >> 1) & 3) >> (effect->player & 31) & 1) {
                Dialog_Answer = 0;
            } else {
                CALL(Dialog_SetText, STR(0x10e, "Use the effect now?"));
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            }
        }
        Ask_CostStep = (uint16_t)(((Ask_CostStep & 0xff00) + 0x100) ^ (Ask_CostStep & 0xff));
        return 0;
    }

    if (step == 1) {
        uint16_t answer = Dialog_Answer;
        effect->targets[0] = answer;
        if (answer != 0) {
            CALL(Cost_PayLife, effect, unused);
        }
        return 1;
    }

    return 1;
}
