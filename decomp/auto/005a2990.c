#include "../types/battle.h"
#include "../types/chain.h"
#include "../types/events.h"

/* sets the low byte of Duel_PhaseStep, keeping the bits of the mask */
static void set_damage_substep(uint32_t kept, uint32_t substep)
{
    uint16_t old = Duel_PhaseStep;
    Duel_PhaseStep = (uint16_t)((old & kept) | substep);
}

/* one step of a battle: takes the life points, after asking about Kuriboh in the hand */
GAME_FN(0x5a2990, CDECLCALL, uint32_t, BattleStep_Damage, (uint32_t player))
{
    uint32_t state = Battle_State;
    Fighter *mine = &BATTLE.fighters[player];
    Fighter *theirs = &BATTLE.fighters[1 - player];
    uint32_t defender = (state >> 1) & 1u;
    uint32_t substep = DUEL.battle_substep;

    if (substep > 11) {
        return 1;
    }

    switch (substep) {
    case 0: {
        /* may a card in the other side's hand stop the damage it is about to take? */
        if ((state & 0x40) != 0)
            break;
        if ((theirs->reflects ^ defender) != 1 - player)
            break;
        if (theirs->damage == 0)
            break;

        Player *them = &PLAYERS[(0xffffffff - player) & 1];
        for (uint32_t i = 0; i < them->hand_count; i++) {
            if ((uint16_t)CALL(Card_Kind, them->hand[i].id) != KIND_KURIBOH &&
                (uint16_t)CALL(Card_Kind, them->hand[i].id) != KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE)
                continue;

            /* the card as an Effect, to ask whether it can be used */
            uint32_t card = them->hand[i].word;
            Effect effect;
            FIELD(uint32_t, &effect, 0x06) = 0;
            effect.id = (uint16_t)(card & 0xfff);
            FIELD(uint32_t, &effect, 0x0a) = 0;
            FIELD(uint32_t, &effect, 0x0e) = 0;
            FIELD(uint32_t, &effect, 0x02) = 0;
            FIELD(uint16_t, &effect, 0x12) = 0;

            effect.from = (uint16_t)(((0xffff - player) & 1) | (PLACE_HAND << 1));
            effect.flags ^= (uint16_t)(((Card_Serial(card) << 5) ^ FIELD(uint32_t, &effect, 0x04)) & 0x1fe0);
            effect.from = (uint16_t)((FIELD(uint32_t, &effect, 0x02) & 0xc37f) | (TRIGGER_BATTLE_CALCULATED << 6));

            if (CALL(Effect_CanUse, (uint32_t)&effect, 0) != 0) {
                set_damage_substep(0xff0a, 10);
                return 0;
            }
        }
        break;
    }

    case 1:
        CALL(Trigger_Hold);
        CALL(Battle_DealDamage, mine->reflects ^ player, mine->damage, (uint32_t)theirs, (uint32_t)mine);
        CALL(Battle_DealDamage, theirs->reflects ^ defender, theirs->damage, (uint32_t)mine, (uint32_t)theirs);
        CALL(Trigger_Release);
        break;

    case 2:
        CALL(Field_RunOrichalcosShunoros);
        break;

    case 10:
        CALL(Question_YesNo, defender, KIND_KURIBOH);
        break;

    case 11: {
        if (Question_Result != 0) {
            Player *them = &PLAYERS[defender & 1];

            if (them->hand_count != 0) {
                uint32_t *hand_entry =
                    (uint32_t *)((uint8_t *)guest_frame() + 0x30u);
                uint32_t i = 0;

                *hand_entry = (uint32_t)&them->hand[0];
                for (;;) {
                    uint32_t id = them->hand[i].id;
                    uint32_t matched = (uint16_t)CALL(Card_Kind, id) == KIND_KURIBOH;

                    if (!matched)
                        matched = (uint16_t)CALL(Card_Kind, id) == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE;

                    if (matched) {
                        uint32_t serial = Card_Serial(them->hand[i].word);
                        CALL(Event_ShowEffectAt, defender, PLACE_HAND, id, serial);
                        theirs->damage = 0;
                        CALL(Event_Post, EVENT_OF(defender, EVENT_CLEAR_BATTLE), 0, 0, 0);
                        CALL(Hand_Use, defender, i);
                        CALL(Player_PayChainEnergy, defender);
                        break;
                    }

                    ++i;
                    *hand_entry = (uint32_t)&them->hand[i];
                    if (!(i < them->hand_count))
                        break;
                }
            }
        }
        set_damage_substep(0xff01, 1);
        return 0;
    }

    default:
        return 1;
    }

    uint16_t old = Duel_PhaseStep;
    Duel_PhaseStep = (uint16_t)((old & 0xff00) | ((old + 1) & 0xff));
    return 0;
}
