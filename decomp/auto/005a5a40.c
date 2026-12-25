#include "../types/cursor.h"
#include "../types/events.h"

static uint32_t go_to_turn_substep(uint32_t substep)
{
    Duel_TurnStep = (uint16_t)((Duel_TurnStep & 0xff) | substep << 8);
    return 0;
}

static uint16_t one_substep_on(uint16_t step)
{
    return (uint16_t)(((uint32_t)(step & 0xff00) + 0x100) ^ (uint32_t)(step & 0xff));
}

static uint32_t next_turn_substep(void)
{
    Duel_TurnStep = one_substep_on(Duel_TurnStep);
    return 0;
}

/* main phases and battle of a player who isn't the computer */
GAME_FN(0x5a5a40, THISCALL, uint32_t, MainPhase_Run, (void *self)) {
    switch (Duel_TurnStep >> 8) {
    case 0: {
        uint16_t phase = DUEL.phase.word;
        uint32_t player_state = (phase & 1) ? Player1_State : Player_State;
        if (player_state & 0x800000) return 1;
        CALL(Event_Post, (uint32_t)(phase & 1) << 15 | EVENT_SHOW_MAIN1_PHASE, 0, 0, 0);
        uint16_t step = Duel_TurnStep;
        Menu_State &= 0xfffc;
        Duel_TurnStep = one_substep_on(step);
        return 0;
    }
    case 10:
        if (CALL(Player_CanBattle, DUEL.phase.player) != 0) {
            CALL(Dialog_SetText, 0xe5);
            CALL(Dialog_SetKind, DIALOG_THREE_CHOICES, 2);
            return go_to_turn_substep(20);
        }
        CALL(Dialog_SetText, 0xe6);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return next_turn_substep();
    case 11:
        if (Dialog_Answer != 0) return 1;
        return go_to_turn_substep(1);
    case 20: {
        uint16_t answer = Dialog_Answer;
        if (answer == 0) {
            DUEL.skip_main2 = 0;
            DUEL.phase.battle_step = 0;
            return next_turn_substep();
        }
        if (answer == 1) return 1;
        return go_to_turn_substep(1);
    }
    case 21:
        if (CALL(Battle_Run, DUEL.phase.player) == 0) return 0;
        if (DUEL.skip_main2) return 1;
        CALL(Event_Post, ((uint32_t)self & 0xffff0000) | EVENT_OF(DUEL.phase.player, EVENT_SHOW_MAIN2_PHASE), 0, 0, 0);
        return go_to_turn_substep(1);
    default: {
        if (CALL(Menu_RunAtCursor) != 0) return 0;
        if (Input_Pressed & INPUT_CANCEL) go_to_turn_substep(10);
        uint32_t clicked = CALL(Phase_GetClicked);
        if (clicked == PHASE_BATTLE) {
            CALL(Sound_PlayMenu, 1);
            uint16_t step = Duel_TurnStep;
            DUEL.skip_main2 = 0;
            DUEL.phase.battle_step = 0;
            Duel_TurnStep = (uint16_t)((step & 0xff) | 0x1500);
            return 0;
        }
        if (clicked == PHASE_END) {
            CALL(Sound_PlayMenu, 1);
            return 1;
        }
        return 0;
    }
    }
}
