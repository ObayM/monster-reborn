#include "../types/battle.h"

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
