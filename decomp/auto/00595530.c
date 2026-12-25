#include "../types/cursor.h"

/* the question for Shift, in steps: it ends in Ask_FairysHandMirror or Ask_NewAttackTarget */
GAME_FN(0x595530, CDECLCALL, uint32_t, Ask_Shift, (Effect *effect, Effect *cause)) {
    uint8_t step = Ask_TargetStep;

    if (step == 0x0a) {
        if (IS_COMPUTER(effect->player)) {
            Dialog_Answer = 2;
        } else {
            CALL(Dialog_SetText, 0x109);        /* "Change the target of attack?" */
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            step = Ask_TargetStep;              /* the dialog calls may have moved it */
        }
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint8_t)((step + 1) ^ step);
        return 0;
    }

    if (step == 0) {
        uint32_t result = CALL(CanUse_Shift, effect, cause, 0);
        uint32_t can_switch = 0;
        if (effect->index == 0x12) {
            uint32_t player = effect->player;
            uint32_t value = effect->value;
            if ((uint8_t)value != player && (uint8_t)(value >> 16) == player &&
                CALL(Effect_CountTargets, effect) != 0)
                can_switch = 1;
        }
        if (result == 2 && can_switch) {
            uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = (word & 0xff0a) | 0x0a;
            return 0;
        }
        effect->targets[1] = (result == 2) ? 1 : 2;
    } else if (step == 0x0b) {
        effect->targets[1] = Dialog_Answer + 1;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff00;
    }

    uint16_t next_ask = effect->targets[1];
    if (next_ask == 1)
        return CALL(Ask_FairysHandMirror, effect, cause);
    if (next_ask == 2)
        return CALL(Ask_NewAttackTarget, effect, cause);
    return 1;
}
