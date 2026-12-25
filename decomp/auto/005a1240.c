#include "../types/battle.h"
#include "../types/cpu.h"
#include "../types/cursor.h"
#include "../types/events.h"

/* the player goes on from the battle phase, with or without a main phase 2 after it */
static void end_battle_step(void) {
    uint32_t phase = Duel_Phase;
    Duel_PhaseStep &= 0xff00;
    DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
}

/* on to substep 10, which waits for the player's answer */
static void wait_for_answer(void) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xff0a;
    Duel_PhaseStep = (uint16_t)(step | 0xa);
}

/* one step of a battle: the computer or the player picks the monster that attacks,
 * or the player asks to leave the battle phase */
GAME_FN(0x5a1240, CDECLCALL, uint32_t, BattleStep_PickAttacker, (uint32_t player)) {
    uint32_t substep = DUEL.battle_substep;
    BATTLE.attacker = player;

    switch (substep) {
    case 0: {
        CALL(Duel_ChangeFlag, DUEL_FLAG_IN_DAMAGE, 0);
        CALL(Player_UpdateAttackers, ADDR(PLAYERS[0]), player, 0, 0);
        uint32_t viewer = SEATS.viewer;
        BATTLE.is_direct = 0;
        BATTLE.zero_attack = 0;
        BATTLE.by_effect = 0;
        if (player == viewer)
            CALL(Cursor_Set, player, 0, 0);
        CALL(Event_Post, EVENT_SHOW_ATTACKERS, PLAYER_OF(player)->can_attack, 0, 0);
        uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
        uint32_t low = GAME_VAR(uint8_t, ADDR(Duel_PhaseStep));
        Duel_PhaseStep ^= (uint16_t)(((step + 1) ^ low) & 0xff);
        return 0;
    }
    case 1: {
        if (IS_COMPUTER(player)) {
            if (CALL(Cpu_PickAttacker, player) != 0) {
                uint32_t pick = CPU_PLAN.attack.attacker;
                BATTLE.state = (BATTLE.state & 0xf8e7) | (pick << 8);
                return 1;
            }
            end_battle_step();
            return 0;
        }
        uint32_t picked = 0;
        if (CALL(Menu_RunAtCursor) != 0)
            return 0;
        uint32_t clicked = CALL(Phase_GetClicked);
        if ((int32_t)clicked > 0 && CALL(Player_HasMark, player, KIND_WEATHER_REPORT) != 0) {
            picked = 2;
        } else if (clicked == PHASE_MAIN2) {
            CALL(Sound_PlayMenu, 1);
            Dialog_Answer = 0;
            wait_for_answer();
            return 0;
        } else if (clicked == PHASE_END) {
            CALL(Sound_PlayMenu, 1);
            Dialog_Answer = 1;
            wait_for_answer();
            return 0;
        }
        if (Input_Pressed & INPUT_CANCEL)
            picked = CALL(Player_HasMark, player, KIND_WEATHER_REPORT) + 1;
        if (picked == 0)
            return 0;
        CALL(Dialog_SetText, 0xdd - (picked == 2));
        CALL(Dialog_SetKind, DIALOG_THREE_CHOICES, 2);
        wait_for_answer();
        return 0;
    }
    case 10: {
        if (Dialog_Answer == 2) {
            uint16_t step = Duel_PhaseStep;
            Duel_PhaseStep = (uint16_t)((step & 0xff01) | 1);
            return 0;
        }
        uint32_t has_mark = CALL(Player_HasMark, player, KIND_WEATHER_REPORT);
        uint32_t diff = Dialog_Answer - has_mark;
        if (diff == 0xffffffff) {
            uint32_t phase = Duel_Phase;
            Duel_PhaseStep &= 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x7fff;
            DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
            return 0;
        }
        if (diff == 0) {
            uint32_t phase = Duel_Phase;
            Duel_PhaseStep &= 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x7fff;
            DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
            CALL(Player_DropMark, player, KIND_WEATHER_REPORT, 1);
            return 0;
        }
        if (diff == 1) {
            uint32_t phase = Duel_Phase;
            Duel_PhaseStep &= 0xff00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) |= 0x8000;
            DUEL.phase.word = (uint16_t)((phase & 0xff) | (BATTLE_STEP_END << 8));
            return 0;
        }
        return 0;
    }
    }
    BATTLE.is_paid = 0;
    BATTLE.costs_done = 0;
    BATTLE.new_target = 0;
    CALL(AttackDisplay_SetAttacker, BATTLE.attacker_place);
    return 1;
}
