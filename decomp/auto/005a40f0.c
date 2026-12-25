#include "../types/events.h"

/* runs the battle on from the damage step */
GAME_FN(0x5a40f0, CDECLCALL, uint32_t, Battle_FinishFight, (uint32_t arg, uint32_t mark_attacked)) {
    /* the question's step field: 0 the first time here, 1 to run the battle on */
    uint32_t step = (GAME_VAR(uint32_t, ADDR(Question_State)) & 0xffff) >> 9;

    if (step == 0) {
        uint8_t phase = Duel_Phase;
        uint32_t phase_step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));

        /* the battle step goes back to flipping the target, its substep to 1 */
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(phase | (BATTLE_STEP_FLIP_TARGET << 8));
        Duel_PhaseStep = (uint16_t)((phase_step & 0xff01) | 1);

        CALL(Duel_ChangeFlag, DUEL_FLAG_IN_DAMAGE, 1);

        if (mark_attacked != 0) {
            uint32_t battle = Battle_State;
            uint32_t attacker_place = Battle_Places & 7;
            CALL(Event_Post, (battle << 15) | EVENT_MARK_ATTACKED, attacker_place, 1, 0);
        }

        /* BATTLE.by_effect: the fight carries on from an effect, and the question goes one step on */
        uint32_t question = GAME_VAR(uint32_t, ADDR(Question_State));
        GAME_VAR(uint8_t, ADDR(Battle_State)) |= 0x40;
        Question_State = (uint16_t)(((question & 0xfe00) + 0x200) ^ (question & 0x1ff));
        return 0;
    } else if (step == 1) {
        CALL(Battle_Run, arg);
        return (GAME_VAR(uint16_t, ADDR(Duel_Phase)) & 0xff00) == (BATTLE_STEP_FLIP_EFFECTS << 8);
    }

    return 0;
}
