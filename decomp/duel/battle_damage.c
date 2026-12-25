/* The battle phase from the fight to its end */
#include "../types/battle.h"
#include "../cards.h"
#include "../types/chain.h"

/* One substep of a fight: the attacked monster is turned face up if it was set, its flip
 * effect and the cards that answer to a flip get their turn, then on to the next substep. */
static uint32_t table_read32(uint32_t offset) {
    return GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
}

static uint16_t table_read16(uint32_t offset) {
    return GAME_VAR(uint16_t, ADDR(Place_Card) + offset);
}

static uint8_t table_read8(uint32_t offset) {
    return GAME_VAR(uint8_t, ADDR(Place_Card) + offset);
}

/* on to the battle's next substep, leaving the phase's own step beside it alone */
static void advance_state(void) {
    uint32_t next = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint8_t substep = GAME_VAR(uint8_t, ADDR(Duel_PhaseStep));
    next = next + 1u;
    uint32_t changed = (next ^ (uint32_t)substep) & 0xffu;
    Duel_PhaseStep = (uint16_t)(Duel_PhaseStep ^ (uint16_t)changed);
}

GAME_FN(0x5a22c0, CDECLCALL, uint32_t, BattleStep_FlipTarget, (void)) {
    uint32_t state = Battle_State;
    uint16_t flags = (uint16_t)state;

    uint32_t attacker_player = flags & 1u;
    uint32_t target_player = (flags >> 1) & 1u;
    uint32_t attacker_place = (flags >> 8) & 7u;
    uint32_t target_place = (flags >> 11) & 7u;

    uint32_t attacker_offset = attacker_place * 0x90u + attacker_player * 0xd44u;
    uint32_t attacker_card = table_read32(attacker_offset);
    uint32_t attacker_id = attacker_card & 0xfffu;

    uint32_t target_offset = target_place * 0x90u + target_player * 0xd44u;
    uint32_t target_card = table_read32(target_offset);
    uint32_t target_id = target_card & 0xfffu;

    uint32_t spots = (((target_place << 8) | target_player) << 16) |
                     ((attacker_place << 8) | attacker_player);

    uint32_t substep = GAME_VAR(uint8_t, ADDR(Duel_PhaseStep));

    switch (substep) {
    case 0:
        CALL(Duel_ChangeFlag, DUEL_FLAG_IN_DAMAGE, 1u);
        {
            uint32_t now = Battle_State;
            uint32_t number = (now << 15) | EVENT_MARK_ATTACKED;
            uint32_t place = (uint32_t)Battle_Places & 7u;
            CALL(Event_Post, number, place, 1u, 0u);
        }
        break;

    case 1:
        {
            uint8_t now = GAME_VAR(uint8_t, ADDR(Battle_State));
            Battle_FlippedCard = 0;
            if ((now & 4u) == 0 && (table_read8(target_offset + 6u) & 2u) == 0) {
                uint32_t state_now;
                uint16_t flags_now;
                uint32_t player, place, offset, card;

                CALL(Place_TurnOver, target_player, target_place, 0u, 0u);

                state_now = Battle_State;
                flags_now = (uint16_t)state_now;
                player = (flags_now >> 1) & 1u;
                place = (flags_now >> 11) & 7u;
                offset = place * 0x90u + player * 0xd44u;
                card = (uint32_t)(table_read16(offset) & 0xfffu);
                CALL(Event_ShowFlip, player, card);

                state_now = Battle_State;
                flags_now = (uint16_t)state_now;
                player = (flags_now >> 1) & 1u;
                place = (flags_now >> 11) & 7u;
                offset = place * 0x90u + player * 0xd44u;
                card = (uint32_t)(table_read16(offset) & 0xfffu);
                Battle_FlippedCard = (uint16_t)card;
            }
        }
        break;

    case 2:
        {
            /* the attacker's effect that makes itself ready when it fights */
            uint32_t attacker_serial = ((attacker_card >> 12) & 1u) +
                                       ((attacker_card >> 24) & 0x7fu) * 2u;
            if (CALL(Card_IsProhibited, attacker_id, attacker_serial) == 0) {
                if ((uint16_t)CALL(Card_Kind, attacker_id) == KIND_GOBLIN_ELITE_ATTACK_FORCE) {
                    uint32_t now = Battle_State;
                    uint32_t number = (now << 15) | EVENT_SET_EFFECT_READY;
                    uint32_t place = (uint32_t)Battle_Places & 7u;
                    CALL(Event_Post, number, place, 0u, 0u);
                }
            }

            if ((GAME_VAR(uint8_t, ADDR(Battle_State)) & 4u) == 0) {
                uint32_t now = Battle_State;
                uint16_t now_flags = (uint16_t)now;
                uint32_t player = (now_flags >> 1) & 1u;
                uint32_t place = (now_flags >> 11) & 7u;
                uint32_t offset = place * 0x90u + player * 0xd44u;
                uint32_t card = table_read32(offset);
                uint32_t serial = ((card >> 12) & 1u) + ((card >> 24) & 0x7fu) * 2u;

                /* Big Shield Gardna: while in defense position, the attack is turned back */
                if (CALL(Card_IsProhibited, target_id, serial) == 0) {
                    if ((uint16_t)CALL(Card_Kind, target_id) == KIND_BIG_SHIELD_GARDNA) {
                        now = Battle_State;
                        now_flags = (uint16_t)now;
                        player = (now_flags >> 1) & 1u;
                        place = (now_flags >> 11) & 7u;
                        offset = place * 0x90u + player * 0xd44u;

                        if ((table_read8(offset + 6u) & 1u) != 0) {
                            uint32_t spot = (place << 8) | player;
                            uint32_t id = (uint32_t)(table_read16(offset) & 0xfffu);
                            CALL(Event_AddLink, player, id, spot, LINK_MARK);
                        }
                    }
                }
            }

            if ((GAME_VAR(uint8_t, ADDR(Battle_State)) & 0x40u) != 0) {
                return 1u;
            }
        }
        break;

    case 3:
        {
            /* the target changed hands during the fight: its flip effect comes */
            uint8_t now = GAME_VAR(uint8_t, ADDR(Battle_State));
            uint8_t old_target = (uint8_t)(flags >> 1);

            if ((now & 4u) == 0 && (((old_target ^ now) & 1u) != 0)) {
                uint32_t card = (uint32_t)(table_read16(target_offset) & 0xfffu);
                uint32_t kind = (uint16_t)CALL(Card_Kind, card);
                int use_effect = 0;

                if (kind > KIND_ANCIENT_LAMP) {
                    if (kind == KIND_MAGICIANS_VALKYRIA) {
                        use_effect = 1;
                    }
                } else if (kind == KIND_ANCIENT_LAMP || kind == KIND_BLAST_SPHERE || kind == KIND_KISEITAI) {
                    if (Battle_FlippedCard != 0) {
                        use_effect = 1;
                    }
                }

                if (use_effect) {
                    uint32_t state_now = Battle_State;
                    uint16_t flags_now = (uint16_t)state_now;
                    uint32_t player = (flags_now >> 1) & 1u;
                    uint32_t place = (flags_now >> 11) & 7u;
                    uint32_t offset = place * 0x90u + player * 0xd44u;
                    uint32_t target_now = table_read32(offset);
                    uint32_t serial = ((target_now >> 12) & 1u) + ((target_now >> 24) & 0x7fu) * 2u;
                    uint32_t effect = (((((flags_now & 0xfffeu) << 14) | place | 0x2620u) << 16) |
                                       (target_now & 0xfffu));
                    CALL(Effect_Queue, effect, serial, spots);
                }
            }

            {
                uint32_t turn_player = (uint32_t)Duel_Phase & 1u;
                CALL(Trigger_Post, turn_player, 0x13u, spots);
            }
        }
        break;

    default:
        return 1u;
    }

    advance_state();
    return 0u;
}

/* a side of the battle: 0 flags (0x20 in defense), 2 the card, 4 attack, 8 defense, 12 damage to its player */
#define FIGHTER(player) (ADDR(Battle_Fighters) + (player) * 0x10)
#define OTHER_FIGHTER(player) (ADDR(Battle_Fighters) + 0x10 - (player) * 0x10)
#define FLAGS(fighter) GAME_VAR(uint8_t, fighter)
#define DAMAGE(fighter) GAME_VAR(uint32_t, (fighter) + 12)

static uint32_t summary(uint32_t fighter)
{
    uint32_t flags = FLAGS(fighter);
    return (flags >> 6) << 3 | (DAMAGE(fighter) != 0) << 2 | (flags >> 4 & 1) << 1 | (flags >> 5 & 1);
}

/* Works out a battle's stats and result, then reports the damage and who leaves the table. */
GAME_FN(0x5a2740, CDECLCALL, uint32_t, BattleStep_Calculate, (uint32_t player))
{
    switch (DUEL.battle_substep) {
    case 0:
        send_message(Battle_State << 15 | EVENT_CALCULATE_BATTLE,
            GAME_VAR(uint16_t, FIGHTER(0) + 2), GAME_VAR(uint16_t, FIGHTER(1) + 2), 0);
        CALL(Battle_CalcStats, 1);
        if (!(GAME_VAR(uint8_t, ADDR(Battle_State)) & 0x40)) {
            uint32_t other_fighter = OTHER_FIGHTER(player);
            uint32_t opposing_value = GAME_VAR(uint16_t, other_fighter + (FLAGS(other_fighter) & 0x20 ? 8 : 4));
            CALL(Trigger_Post, TURN_OF, 0xd,
                opposing_value << 16 | GAME_VAR(uint16_t, FIGHTER(player) + 4));
        }
        break;
    case 1:
        CALL(Battle_CalcResult, 1);
        break;
    case 2: {
        uint32_t damage0 = DAMAGE(FIGHTER(0)), damage1 = DAMAGE(FIGHTER(1));
        if (damage0 > 0xffff) damage0 = 0xffff;
        if (damage1 > 0xffff) damage1 = 0xffff;
        send_message(Battle_State << 15 | EVENT_SHOW_BATTLE, damage0, damage1,
            summary(FIGHTER(1)) << 8 | summary(FIGHTER(0)));
        break;
    }
    case 3: {
        uint32_t state = Battle_State;
        if (FLAGS(FIGHTER(state & 1)) & 0x10)
            send_message(state << 15 | EVENT_FIGHTER_LEAVES, state >> 8 & 7, 0, 0);
        state = Battle_State;
        if (FLAGS(OTHER_FIGHTER(state & 1)) & 0x10)
            send_message((state & 2) << 14 | EVENT_FIGHTER_LEAVES, state >> 11 & 7, 1, 0);
    }
    default:
        return 1;
    }
    DUEL.battle_substep++;
    return 0;
}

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

/* the attacking monster's card */
static void attacker_effect(uint32_t attacker, uint32_t defender) {
    Fighter *mine = &BATTLE.fighters[attacker];
    Fighter *theirs = &BATTLE.fighters[1 - attacker];

    uint32_t serial = mine->serial;
    if (CALL(Card_IsProhibited, mine->card, serial) != 0)
        return;

    uint32_t state = Battle_State;
    uint32_t card = mine->card;
    uint32_t desc = (((state & 0x700) | (attacker << 23) | 0x282000) << 8) | card;
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;

    if (kind <= KIND_SWORDSMAN_FROM_A_FOREIGN_LAND) {
        if (kind == KIND_SWORDSMAN_FROM_A_FOREIGN_LAND || kind == KIND_CYBER_DRAGON_ZWEI) {
            state = Battle_State;
            CALL(Event_ShowEffect, attacker, mine->card, (state >> 8) & 7);
            state = Battle_State;
            CALL(Event_Post, EVENT_OF(defender, EVENT_SET_TURNS_LEFT), (state >> 11) & 7, 5, 0);
        } else if (kind == KIND_DD_WARRIOR_LADY) {
            CALL(Effect_Queue, desc, mine->serial, 0);
        }
    } else if (kind == KIND_ZOMBYRA_THE_DARK) {
        if (theirs->is_destroyed) {
            state = Battle_State;
            uint32_t place = (state >> 8) & 7;
            if (PLAYERS[attacker & 1].places[place].card.id != 0) {
                CALL(Event_ShowEffect, attacker, mine->card, place);
                uint32_t spot = TABLE_SPOT(attacker & 0xff, BATTLE.attacker_place);
                uint32_t linked_card = CALL(Card_FromKind, KIND_ZOMBYRA_THE_DARK);
                CALL(Event_AddLink, attacker, linked_card, spot, LINK_LASTING_MARK);
            }
        }
    }
}

/* one step of a battle: the battle effects that trigger once the damage is worked out,
 * first the attacker's card, then the defender's */
GAME_FN(0x5a2d60, CDECLCALL, uint32_t, BattleStep_FlipEffects, (uint32_t attacker)) {
    uint32_t state = Battle_State;
    uint32_t defender = (state >> 1) & 1;

    if ((state & 4) != 0)       /* a direct attack has no flip effects */
        return 1;

    attacker_effect(attacker, defender);

    Fighter *mine = &BATTLE.fighters[attacker];
    Fighter *theirs = &BATTLE.fighters[1 - attacker];

    uint32_t serial = theirs->serial;
    if (CALL(Card_IsProhibited, theirs->card, serial) != 0)
        return 1;

    state = Battle_State;
    uint32_t card = theirs->card;
    uint32_t desc = (((state & 0x3800) | (defender << 26) | 0x1410000) << 5) | card;
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;

    if (kind > KIND_HARPIE_LADY_3) {
        if (kind == KIND_WALL_OF_ILLUSION) {
            CALL(Effect_Queue, desc, theirs->serial, 0);
        } else if (kind == KIND_ZOMBYRA_THE_DARK) {
            if (mine->is_destroyed) {
                state = Battle_State;
                uint32_t place = (state >> 11) & 7;
                if (PLAYERS[defender & 1].places[place].card.id != 0) {
                    CALL(Event_ShowEffect, defender, theirs->card, place);
                    state = Battle_State;
                    uint32_t spot = TABLE_SPOT(defender & 0xff, (state >> 11) & 7);
                    uint32_t linked_card = CALL(Card_FromKind, KIND_ZOMBYRA_THE_DARK);
                    CALL(Event_AddLink, defender, linked_card, spot, LINK_LASTING_MARK);
                }
            }
        }
    } else if (kind == KIND_HARPIE_LADY_3) {
        state = Battle_State;
        if ((CALL(Monster_Race, attacker, (state >> 8) & 7) & 0xffff) != 2) {
            CALL(Event_ShowEffect, defender, theirs->card, (state >> 11) & 7);
            state = Battle_State;
            uint32_t linked_card = theirs->card;
            uint32_t spot = TABLE_SPOT(state & 1, (state >> 8) & 7);
            CALL(Event_AddLink, state & 1, linked_card, spot, (2 << 4) | LINK_MARK);
        }
    } else if (kind == KIND_DD_WARRIOR_LADY) {
        CALL(Effect_Queue, desc, theirs->serial, 0);
    } else if (kind == KIND_STEEL_SCORPION) {
        state = Battle_State;
        if ((CALL(Monster_Race, attacker, (state >> 8) & 7) & 0xffff) != 7) {
            state = Battle_State;
            CALL(Event_ShowEffect, defender, theirs->card, (state >> 11) & 7);
            CALL(Event_Post, EVENT_OF(attacker, EVENT_SET_TURNS_LEFT), BATTLE.attacker_place, 3, 0);
        }
    }

    /* the monster the defender flipped up this fight */
    uint32_t flipped_card = BATTLE.flipped_card;

    if (flipped_card != 0 && CALL(Card_HasFlipEffect, flipped_card, 1) != 0) {
        uint32_t flags = theirs->flags;
        uint32_t marked = (((flags & 0x2e) | (defender & 1)) | 0x40) & 0xff;
        uint32_t value = (marked << 8) | (flags >> 8);

        value |= attacker & 0xc000;
        value &= 0xffff;

        if (CALL(Effect_CanQueue, desc, value & 0xff, value) != 0) {
            uint32_t flipped_kind = CALL(Card_Kind, BATTLE.flipped_card);
            CALL(Event_Post, EVENT_OF(defender, EVENT_FLIP_VOICE), flipped_kind, 1, 0);
            CALL(Effect_Queue, desc, theirs->serial, value);
        }
    }

    return 1;
}

/* the fighters and the cards on the table are read from memory every time */
#define AGAIN(field) (*(volatile __typeof__(field) *)&(field))
#define SERIAL_OF(fighter) AGAIN(((uint8_t *)&(fighter)->flags)[1])

/* how hard a monster beaten in battle goes, asked about before it's taken off the table */
static uint32_t destroy_mode(uint32_t card, uint32_t arg)
{
    uint32_t kind = CALL(Card_Kind, arg);
    if ((uint16_t)kind >= KIND_INSECT_MONSTER_TOKEN) {
        uint32_t again = CALL(Card_Kind, (kind & 0xffff0000) | card);
        if ((uint16_t)again <= KIND_SLIME_TOKEN) return 15;
    }
    return (int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) > 0 ? 15 : 14;
}

static void destroy_fighter(uint32_t cause, Place *card_place, uint32_t was_attacked)
{
    CALL(Monster_DestroyInBattle, cause >> 8 & 1, cause >> 9 & 0xf, card_place, was_attacked, cause);
}

static uint32_t is_prohibited(Fighter *fighter)
{
    uint32_t flags = AGAIN(fighter->flags);
    return CALL(Card_IsProhibited, AGAIN(fighter->card), flags >> 8);
}

/* the mark a card leaves behind, with the serial number of the card it's about */
static uint32_t mark_of(const Place *spot)
{
    return Card_Serial(AGAIN(spot->card.word)) << 8 | LINK_MARK;
}

/* the beaten ones go to the graveyard */
GAME_FN(0x5a31a0, CDECLCALL, uint32_t, BattleStep_Destroy, (uint32_t player)) {
    uint32_t state = Battle_State;
    Fighter *mine = &BATTLE.fighters[player];
    uint32_t before = AGAIN(mine->flags);
    uint32_t other = state >> 1 & 1;
    Fighter *foe = &BATTLE.fighters[1 - player];
    uint32_t foe_before = AGAIN(foe->flags);
    uint32_t place = before >> 1 & 7;
    uint32_t foe_place = foe_before >> 1 & 7;
    uint32_t destroyed = before & 0x10;
    uint32_t foe_destroyed = foe_before & 0x10;

    Place *my_card = destroyed ? &BATTLE.attacker_copy : PLACE_OF(player, place);
    Place *foe_card = foe_destroyed ? &BATTLE.target_copy : PLACE_OF(other, foe_place);
    uint32_t beaten = 0;
    if (destroyed) beaten = BATTLE.attacker_copy.card.id != 0;
    uint32_t foe_beaten = 0;
    if (foe_destroyed) foe_beaten = BATTLE.target_copy.card.id != 0;
    /* each still lies where it fought */
    uint32_t still_there = Card_Serial(AGAIN(PLACE_OF(player, place)->card.word)) == before >> 8;
    uint32_t foe_still_there = Card_Serial(AGAIN(PLACE_OF(other, foe_place)->card.word)) == foe_before >> 8;

    if (state & 4) return 1;
    uint32_t substep = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xff;
    if (substep != 0 && substep != 1) return 1;

    if (substep == 1) {
        CALL(Trigger_Hold);

        uint32_t flags = AGAIN(mine->flags);
        if (flags & 0x10) {
            uint32_t cause = (other << 9 | (flags & 0x2e) | (player & 1) | 0x1c0) << 8 | flags >> 8;
            uint32_t card = AGAIN(mine->card);
            uint32_t mode = destroy_mode(card, card);
            destroy_fighter((cause & 0xffc3ffff) | (mode & 0xf) << 18, my_card, player != other);
        }
        uint32_t foe_flags = AGAIN(foe->flags);
        if (foe_flags & 0x10) {
            uint32_t cause = ((player & 1) << 9 | (foe_flags & 0x2e) | other | 0x1c0) << 8 | foe_flags >> 8;
            uint32_t card = AGAIN(foe->card);
            /* the original passes the upper half of the fighter's address along */
            uint32_t mode = destroy_mode(card, ((uint32_t)foe & 0xffff0000) | card);
            destroy_fighter((cause & 0xffc3ffff) | (mode & 0xf) << 18, foe_card, player != other);
        }

        if (CALL(Place_HasMark, player, BATTLE.attacker_place, KIND_RELINQUISHED) != 0
            && (uint16_t)CALL(Place_FindAbsorbed, player, BATTLE.attacker_place) != 0xffff)
            CALL(Monster_DestroyAbsorbed, player, BATTLE.attacker_place);
        if (CALL(Place_HasMark, other, BATTLE.target_place, KIND_RELINQUISHED) != 0
            && (uint16_t)CALL(Place_FindAbsorbed, other, BATTLE.target_place) != 0xffff)
            CALL(Monster_DestroyAbsorbed, other, BATTLE.target_place);

        if (CALL(Place_HasMark, other, BATTLE.target_place, KIND_DESTRUCTION_PUNCH) != 0 && still_there) {
            CALL(Event_ShowCard, other, CALL(Card_FromKind, KIND_DESTRUCTION_PUNCH));
            uint32_t punch = (uint16_t)CALL(Card_FromKind, KIND_DESTRUCTION_PUNCH);
            CALL(Place_Destroy, player, BATTLE.attacker_place, 1, punch);
        }
        if (CALL(Place_HasMark, other, BATTLE.target_place, KIND_GENEX_ALLY_DURADARK) != 0 && foe_still_there) {
            CALL(Event_ShowEffect, player, AGAIN(mine->card), BATTLE.attacker_place);
            uint32_t card = AGAIN(mine->card);
            CALL(Place_Destroy, other, BATTLE.target_place, 1, card);
        }

        CALL(Trigger_Release);
    } else {
        if (beaten) {
            if (CALL(Card_IsProhibited, AGAIN(mine->card), before >> 8) == 0) {
                uint32_t kind = (uint16_t)CALL(Card_Kind, AGAIN(mine->card));
                if (kind >= KIND_SLATE_WARRIOR && kind <= KIND_RIGRAS_LEEVER && foe_still_there) {
                    uint32_t at = BATTLE.attacker_place;
                    CALL(Event_ShowEffect, player, AGAIN(mine->card), at);
                    uint32_t spot = TABLE_SPOT(other, BATTLE.target_place);
                    CALL(Event_AddLink, player, AGAIN(mine->card), spot, LINK_LASTING_MARK);
                }
            }
            if (is_prohibited(foe) == 0) {
                uint32_t kind = (uint16_t)CALL(Card_Kind, AGAIN(foe->card));
                if (kind == KIND_INSECT_QUEEN) {
                    if (foe_still_there) {
                        uint32_t spot = TABLE_SPOT(other, BATTLE.target_place);
                        CALL(Event_AddLink, other, AGAIN(foe->card), spot, LINK_MARK);
                    }
                } else if (kind == KIND_MAIDEN_OF_MACABRE) {
                    if (foe_still_there && CALL(Card_IsMonster, AGAIN(mine->card)) != 0) {
                        uint32_t link = SERIAL_OF(mine) << 8 | ((other << 4 | LINK_LASTING_MARK) & 0xff);
                        uint32_t spot = TABLE_SPOT(other, BATTLE.target_place);
                        CALL(Event_AddLink, other, CALL(Card_FromKind, KIND_MAIDEN_OF_MACABRE), spot, link);
                    }
                } else if (kind == KIND_BRAIN_CRUSHER) {
                    uint32_t mark = mark_of(my_card);
                    CALL(Player_AddMark, other, CALL(Card_FromKind, KIND_BRAIN_CRUSHER), mark);
                }
            }
        }

        if (foe_beaten) {
            if (is_prohibited(foe) == 0) {
                uint32_t kind = (uint16_t)CALL(Card_Kind, AGAIN(foe->card));
                if (kind >= KIND_SLATE_WARRIOR && kind <= KIND_RIGRAS_LEEVER && still_there) {
                    uint32_t at = BATTLE.target_place;
                    CALL(Event_ShowEffect, other, AGAIN(foe->card), at);
                    uint32_t spot = TABLE_SPOT(player & 0xff, BATTLE.attacker_place);
                    CALL(Event_AddLink, other, AGAIN(foe->card), spot, LINK_LASTING_MARK);
                }
            }
            if (is_prohibited(mine) == 0) {
                uint32_t kind = (uint16_t)CALL(Card_Kind, AGAIN(mine->card));
                if (kind == KIND_BRAIN_CRUSHER) {
                    uint32_t mark = mark_of(foe_card);
                    CALL(Player_AddMark, player, CALL(Card_FromKind, KIND_BRAIN_CRUSHER), mark);
                } else if (kind == KIND_MAIDEN_OF_MACABRE) {
                    if (still_there && CALL(Card_IsMonster, AGAIN(foe->card)) != 0) {
                        uint32_t low = player & 0xff;
                        uint32_t link = SERIAL_OF(foe) << 8 | ((low << 4 | LINK_LASTING_MARK) & 0xff);
                        uint32_t spot = TABLE_SPOT(low, BATTLE.attacker_place);
                        CALL(Event_AddLink, player, CALL(Card_FromKind, KIND_MAIDEN_OF_MACABRE), spot, link);
                    }
                } else if (kind == KIND_INSECT_QUEEN) {
                    if (still_there) {
                        uint32_t spot = TABLE_SPOT(player & 0xff, BATTLE.attacker_place);
                        CALL(Event_AddLink, player, AGAIN(mine->card), spot, LINK_MARK);
                    }
                }
            }
        }
    }

    uint32_t done = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xff;
    Duel_PhaseStep ^= (uint16_t)(((done + 1) & 0xff) ^ done);
    return 0;
}

GAME_FN(0x5a3a10, CDECLCALL, uint32_t, BattleStep_Next, (uint32_t attacker)) {
    uint32_t state = Battle_State;
    uint32_t defender = (state >> 1) & 1;
    uint32_t target_place = (state >> 0xb) & 7;

    if (CALL(Place_HasMark, defender, target_place, 0x4b1) != 0) {
        target_place = (Battle_State >> 0xb) & 7;
        CALL(Place_PostMarkDrop, defender, target_place, 0x4b1, 0);
        target_place = (Battle_State >> 0xb) & 7;
        if (PLACE_OF(defender, target_place)->defense) {
            uint16_t card = GAME_VAR(uint16_t, ADDR(Fighter2_Card) - (attacker << 4));
            CALL(Event_ShowEffect, defender, card, target_place);
            target_place = (Battle_State >> 0xb) & 7;
            CALL(Monster_SwitchPositionBy, defender, target_place, 0, 0, 0);
        }
    }
    CALL(Duel_ChangeFlag, 0, 0);

    uint8_t phase_byte = Duel_Phase;
    Duel_PhaseStep &= 0xff00u;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(phase_byte | 0x100);
    return 0;
}

/* moves the low byte of Duel_PhaseStep, the substep, one forward */
static void next_end_substep(void)
{
    uint32_t substep = DUEL.battle_substep;
    Duel_PhaseStep ^= (uint16_t)(((substep + 1) ^ substep) & 0xff);
}

/* closes the battle phase, one state at a time */
GAME_FN(0x5a3af0, CDECLCALL, uint32_t, BattleStep_End, (uint32_t player))
{
    switch (DUEL.battle_substep) {
    case 0:
        CALL(Trigger_Post, DUEL.phase.player, TRIGGER_BATTLE_ENDS, 0);
        next_end_substep();
        return 0;

    case 1:
        /* Goblin Elite Attack Force goes into defense position */
        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                Place *spot = &PLAYERS[side & 1].places[place];
                uint32_t card = spot->card.id;

                if (CALL(Place_HasActive, side, place, KIND_GOBLIN_ELITE_ATTACK_FORCE) != 0) {
                    if (!spot->ready && !spot->defense) {
                        CALL(Event_ShowEffect, side, card, place);
                        CALL(Monster_SwitchPositionBy, side, place, 0, 0, 0);
                        CALL(Place_PostMarkDrop, side, place, KIND_GOBLIN_ELITE_ATTACK_FORCE, 1);
                        CALL(Event_AddLink, side, card, TABLE_SPOT(side & 0xff, place & 0xff), 0x2c);
                    }
                }
            }
        }
        next_end_substep();
        return 0;

    case 2:
        /* monsters marked by Sword of Dragon's Soul are destroyed */
        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                if (CALL(Place_HasMark, side, place, KIND_SWORD_OF_DRAGONS_SOUL) != 0) {
                    uint32_t shown = CALL(Card_FromKind, KIND_SWORD_OF_DRAGONS_SOUL);
                    CALL(Event_ShowCard, side, shown);
                    uint32_t destroyer = CALL(Card_FromKind, KIND_SWORD_OF_DRAGONS_SOUL);
                    CALL(Place_Destroy, side, place, 1, destroyer & 0xffff);
                }
            }
        }
        next_end_substep();
        return 0;

    case 3:
        /* a marked Maiden of Macabre puts the card of its mark back on the field, one at a time */
        for (int i = 0; i < 2; ++i) {
            uint32_t side = i & 1;

            for (int place = 0; place < 5; ++place) {
                Place *spot = &PLAYERS[side].places[place];
                uint32_t card = spot->card.id;

                if ((CALL(Card_Kind, card) & 0xffff) != KIND_MAIDEN_OF_MACABRE || !spot->face_up)
                    continue;

                int32_t link = CALL(Place_FindMark, i, place, KIND_MAIDEN_OF_MACABRE);
                if (link < 0)
                    continue;

                uint16_t mark = *(uint16_t *)&PLAYERS[side].places[place].links[link];
                uint32_t owner = (mark >> 4) & 0xf;
                uint32_t serial = mark >> 8;

                int32_t zone = CALL(Field_FindFreeSpellZone, owner);
                uint32_t location = CALL(Card_FindLocation, serial);

                if (zone >= 0 && ((location >> 8) & 0xff) == PLACE_GRAVE) {
                    uint32_t to = TABLE_SPOT(owner, zone & 0xff);
                    uint32_t from = TABLE_SPOT(i & 0xff, place & 0xff);

                    CALL(Event_ShowEffect, i, card, place);
                    CALL(Event_PutOnField, location & 0xff, PLACE_GRAVE, serial, owner, zone, 1, 0);
                    CALL(Place_LinkCard, owner, to, from, LINK_EQUIP_MARK);
                    CALL(Place_PostMarkDrop, i, place, KIND_MAIDEN_OF_MACABRE, 0);
                    return 0;
                }
            }
        }
        next_end_substep();
        return 0;

    case 4:
        for (int i = 0; i < 2; ++i) {
            if (CALL(Player_HasMark, i, KIND_BRAIN_CRUSHER) != 0) {
                uint32_t card = CALL(Card_FromKind, KIND_BRAIN_CRUSHER);
                uint32_t desc = (card & 0xffff) | ((uint32_t)i << 31) | 0x005f0000;

                if (CALL(Effect_Queue, desc, 0, 0) != 0)
                    return 0;

                CALL(Player_DropMark, i, KIND_BRAIN_CRUSHER, 0);
                return 0;
            }
        }
        next_end_substep();
        return 0;

    case 5:
        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                if (PLAYERS[side & 1].places[place].card.id != 0)
                    CALL(Place_PostMarkDrop, side, place, KIND_MAGIC_ARM_SHIELD, 1);
            }
        }
        next_end_substep();
        return 0;

    case 6: {
        /* the monsters marked by Magical Hats are destroyed together */
        uint32_t mask = 0;

        for (int i = 0; i < 2; ++i) {
            uint32_t side = DUEL.phase.player ^ i;

            for (int place = 0; place < 5; ++place) {
                if (PLAYERS[side & 1].places[place].card.id != 0 &&
                    CALL(Place_HasMark, side, place, KIND_MAGICAL_HATS) != 0)
                    mask |= 1u << (((side << 4) + place) & 31);
            }
        }

        CALL(Field_Destroy, 1 - player, 0, mask);
        next_end_substep();
        return 0;
    }

    default:
        CALL(Player_DropMark, player, KIND_THE_DARK_DOOR, 1);

        /* Weather Report gives a second battle phase */
        if (CALL(Player_HasMark, player, KIND_WEATHER_REPORT) != 0) {
            CALL(Player_DropMark, player, KIND_WEATHER_REPORT, 1);
            DUEL.phase.word &= 0x00ff;
            Duel_PhaseStep &= 0xff00;
            return 0;
        }

        return 1;
    }
}

GAME_FN(0x5a4010, CDECLCALL, uint32_t, BattleStep_Close, (uint32_t player)) {
    for (uint32_t p = 0; p < 2; p++) {
        for (uint32_t slot = PLACE_SPELL; slot < PLACE_FIELD; slot++) {
            if ((uint16_t)CALL(Card_Kind, PLACE_OF(p, slot)->card.id) == KIND_FAIRY_BOX)
                CALL(Field_DropLinksTo, p, slot);
        }
    }
    CALL(Player_ChangeFlag, player, PLAYER_FLAG_NO_BATTLE, 1);
    return 1;
}

/* runs the current step of the battle phase; when a step is finished, the substep is cleared and the next step begins */
GAME_FN(0x5a4090, CDECLCALL, uint32_t, Battle_Run, (uint32_t arg)) {
    uint32_t step = (uint32_t)GAME_VAR(uint16_t, ADDR(Duel_Phase)) >> 8;
    uint32_t fn = GAME_VAR(uint32_t, ADDR(Battle_Steps) + step * 4);
    if (fn == 0)
        return 1;
    if (CALL_CDECL(fn, arg) != 0) {
        uint32_t phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
        uint32_t low_byte = Duel_Phase;
        Duel_PhaseStep = Duel_PhaseStep & 0xff00;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(((phase & 0xff00) + 0x100) ^ low_byte);
    }
    return 0;
}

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
