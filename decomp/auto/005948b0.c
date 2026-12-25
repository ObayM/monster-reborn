#include "../types/cursor.h"

static void Adjust_AskStep(int32_t delta)
{
    uint32_t step_word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    uint8_t old_step = (uint8_t)step_word;
    uint8_t new_step = (uint8_t)(old_step + delta);
    uint8_t changed = new_step ^ old_step;
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = step_word ^ (uint32_t)changed;
}

/* Asks for the target and ATK or DEF bonus of 7 Completed. */
GAME_FN(0x5948b0, CDECLCALL, uint32_t, Ask_SevenCompleted, (Effect *effect, uint32_t link))
{
    if (IS_COMPUTER(effect->player)) {
        CALL(Cpu_AskTarget, effect, link, 0x12c);
        CALL(Effect_PushTarget, effect, 1);
        return 1;
    }

    uint8_t state = Ask_TargetStep;
    switch (state) {
    case 0:
        CALL(Dialog_SetText, 0x65);
        effect->target_count = 0;
        break;
    case 1: {
        if (Input_Pressed & INPUT_CANCEL) {
            Adjust_AskStep(-1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xe000e0);
        uint32_t player = CURSOR.now.player;
        if (clicked == 0) {
            return 0;
        }
        uint32_t place = CURSOR.now.index + CURSOR.now.place;
        uint32_t target = ((uint32_t)(uint8_t)place << 8) | (uint8_t)player;
        if (CALL(Target_Equip, effect, target) == 0) {
            return 0;
        }
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0) {
            return 0;
        }
        Adjust_AskStep(1);
        return 0;
    }
    case 2:
        CALL(Dialog_SetText, 0x7f);
        CALL(Dialog_SetKind, 2, 0);
        break;
    case 3: {
        uint32_t answer = GAME_VAR(uint32_t, ADDR(Dialog_Answer));
        CALL(Effect_PushTarget, effect, answer + 1);
        return 1;
    }
    default:
        return 0;
    }

    Adjust_AskStep(1);
    return 0;
}
