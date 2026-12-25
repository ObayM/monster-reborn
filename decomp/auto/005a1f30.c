#include "../types/battle.h"
#include "../types/chain.h"

/* moves the battle substep, the low byte of Duel_PhaseStep, one forward */
static uint32_t NextBattleSubstep(void) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint8_t low = (uint8_t)step;
    uint32_t next = ((step + 1) ^ low) & 0xff;
    uint16_t word = Duel_PhaseStep;
    Duel_PhaseStep = (uint16_t)(word ^ (uint16_t)next);
    return 0;
}

/* face up, and neither negated nor in use */
static int spell_works(const Place *spot) {
    uint32_t state = *(const volatile uint32_t *)&spot->state;
    uint32_t flags = *(const volatile uint8_t *)&spot->flags;
    return ((flags >> 1) & ~(state >> PLACE_FLAG_NEGATED) & ~(state >> PLACE_FLAG_IN_USE) & 1) != 0;
}

/* the declared attack's two places, the way effects and triggers get them */
static uint32_t attack_targets(uint32_t attacker, uint32_t defender) {
    uint32_t battle = Battle_State;
    return (((battle >> 11) & 7) << 24) | ((defender & 1) << 16) | (((battle >> 8) & 7) << 8) | (attacker & 0xff);
}

/* the attack is declared, one state at a time: the targets are remembered, cards that answer to a
 * declaration get their say, and the declare trigger is posted */
GAME_FN(0x5a1f30, CDECLCALL, uint32_t, BattleStep_Declare, (uint32_t attacker)) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint32_t defender = BATTLE.defender;
    uint32_t substep = step & 0xff;

    switch (substep) {
    case 0:
        CALL(Battle_RememberTargets);
        return NextBattleSubstep();

    case 1:
        /* The Dark Door marks the attacking monster */
        if (CALL(Field_CountActiveBoth, KIND_THE_DARK_DOOR) != 0) {
            uint32_t place = BATTLE.attacker_place;
            uint32_t side = attacker & 1;
            uint32_t card = *(const volatile uint32_t *)&PLAYERS[side].places[place].card.word;
            uint32_t serial = Card_Serial(card) & 0xff;
            uint32_t mark = (serial << 8) | LINK_MARK;
            uint32_t id = CALL(Card_FromKind, KIND_THE_DARK_DOOR, mark);
            CALL(Player_AddMark, attacker, id, mark);
        }
        return NextBattleSubstep();

    case 2: {
        /* Mirror Wall on the defender's side ties itself to the attacking monster while it works */
        uint32_t other = 1 - attacker;
        uint32_t place;
        for (place = 5; place < 10; place++) {
            Place *spot = &PLAYERS[other & 1].places[place];
            uint32_t kind = CALL(Card_Kind, *(const volatile uint16_t *)&spot->card & 0xfff);
            if ((uint16_t)kind == KIND_MIRROR_WALL && spell_works(spot)) {
                uint32_t battle = Battle_State;
                int32_t found = (int32_t)CALL(Place_FindLink, attacker, (battle >> 8) & 7, other, place);
                if (found < 0) {
                    uint32_t shown = *(const volatile uint16_t *)&spot->card & 0xfff;
                    CALL(Event_ShowEffect, other, shown, place);
                    uint32_t attacker_place = BATTLE.attacker_place;
                    CALL(Event_AddLink, other, TABLE_SPOT(other & 0xff, place),
                         TABLE_SPOT(attacker & 0xff, attacker_place), LINK_WHILE_OUT);
                }
            }
        }
        return NextBattleSubstep();
    }

    case 3: {
        if (CALL(Battle_CheckTargets, attacker) != 0)
            return 0;
        CALL(Duel_ChangeFlag, DUEL_FLAG_ATTACK_DECLARED, 1);
        /* Fairy Box on the defender's side queues its effect against this attack */
        if (CALL(Field_CountActive, defender, KIND_FAIRY_BOX) != 0) {
            uint32_t place;
            for (place = 5; place < 10; place++) {
                Place *spot = &PLAYERS[defender & 1].places[place];
                uint32_t kind = CALL(Card_Kind, *(const volatile uint16_t *)&spot->card & 0xfff);
                if ((uint16_t)kind == KIND_FAIRY_BOX && spell_works(spot)) {
                    uint32_t targets = attack_targets(attacker, defender);
                    uint32_t card = *(const volatile uint32_t *)&spot->card.word;
                    uint32_t desc = (((place & 0x1f) | (defender << 15) | 0x2420) << 16) | (card & 0xfff);
                    CALL(Effect_Queue, desc, Card_Serial(card), targets);
                }
            }
        }
        {
            uint32_t targets = attack_targets(attacker, defender);
            CALL(Trigger_Post, DUEL.phase.player, TRIGGER_ATTACK, targets);
        }
        return NextBattleSubstep();
    }

    default: {
        uint32_t result = CALL(Battle_CheckTargets, attacker);
        return (result == 0) ? 1 : 0;
    }
    }
}
