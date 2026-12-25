#include "../types/battle.h"
#include "../types/events.h"

static inline uint32_t Serial_Of(uint32_t card)
{
    return ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
}

/* the attack is over, the battle goes back to its step 1 */
static void Battle_CallOff(void)
{
    uint8_t phase = Duel_Phase;
    GAME_VAR(uint16_t, ADDR(Battle_State)) &= 0xfffb;
    Duel_PhaseStep &= 0xff00;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = phase | 0x100;
}

/* did something change so that the attacker has to choose again? */
static uint32_t Battle_NeedsNewTarget(uint32_t changed)
{
    if (BATTLE.is_direct) {
        if ((int32_t)CALL(Field_CountMonsters, BATTLE.defender) > 0 &&
            CALL(Monster_CanHitPlayer, BATTLE.attacker, BATTLE.attacker_place) == 0 &&
            CALL(Monster_AttacksDirectly, BATTLE.attacker, BATTLE.attacker_place) == 0)
            return 1;
        return changed;
    }

    uint32_t defender = BATTLE.defender;
    uint32_t target = BATTLE.target_place;
    uint32_t card = PLACE_OF(defender, target)->card.word;
    if ((card & 0xfff) == 0 || BATTLE.target_serial != Serial_Of(card))
        return 1;
    if (CALL(Place_CountAffecting, defender, target, 0x422) != 0)
        return changed;

    for (uint32_t zone = 0; zone < 5; zone++) {
        uint32_t now = Battle_State & 0xffff;
        if (zone == ((now >> 0xb) & 7))
            continue;
        uint32_t player = (now >> 1) & 1;
        if (PLACE_OF(player, zone)->card.id != 0 && CALL(Place_CountAffecting, player, zone, 0x422) != 0)
            return 1;
    }
    return changed;
}

/* 1 if the attack was called off or has to pick another target */
GAME_FN(0x5a0f00, CDECLCALL, uint32_t, Battle_CheckTargets, (void))
{
    uint32_t player = BATTLE.attacker;
    uint32_t place = BATTLE.attacker_place;

    if (BATTLE.attacker_serial != Serial_Of(PLACE_OF(player, place)->card.word)) {
        Battle_CallOff();
        return 1;
    }
    if (CALL(Monster_CanAttack, player, place, 0) == 0) {
        CALL(Event_Post, Battle_State << 15 | EVENT_MARK_ATTACKED, BATTLE.attacker_place, 1, 0);
        Battle_CallOff();
        return 1;
    }

    uint32_t count = 0;
    for (uint32_t i = 0; i < 5; i++) {
        if (CALL(Monster_CanFight, BATTLE.attacker, BATTLE.attacker_place, BATTLE.defender, i) != 0)
            count++;
    }
    uint32_t changed = 0;
    if (CALL(Field_CountMonsters, BATTLE.defender) != BATTLE.monster_count)
        changed = 1;
    if (count != BATTLE.target_count)
        changed = 1;
    if (Battle_NeedsNewTarget(changed) == 0)
        return 0;

    uint8_t phase = Duel_Phase;
    uint32_t state = Battle_State;
    Duel_PhaseStep &= 0xff00;
    BATTLE.state = (state & 0xfffb) | 0x80;    /* not direct any more, a new target */
    uint32_t attacker_place = (Battle_State >> 8) & 7;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = phase | 0x200;
    CALL(AttackDisplay_SetAttacker, attacker_place);
    CALL(Place_ChangeFlag, BATTLE.attacker, BATTLE.attacker_place, 0x11, 1);
    return 1;
}
