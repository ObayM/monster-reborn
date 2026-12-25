#include "../types/battle.h"
#include "../types/events.h"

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
