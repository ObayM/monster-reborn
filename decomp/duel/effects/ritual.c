/* Ritual summons and their tributes */
#include "../../types/chain.h"
#include "../../types/cursor.h"

GAME_FN(0x598ed0, CDECLCALL, int32_t, Ritual_Find, (uint32_t idx)) {
    uint32_t *entry = (uint32_t *)ADDR(Ritual_List);
    int32_t i = 0;

    if ((*entry & 0x3ffe000) == 0) {
        return -1;
    }
    for (;;) {
        uint16_t kind = (uint16_t)CALL(Card_Kind, idx);
        if ((uint16_t)(*entry >> 13 & 0x1fff) == kind) {
            return i;
        }
        entry++;
        i++;
        if ((*entry & 0x3ffe000) == 0) {
            break;
        }
    }
    return -1;
}

GAME_FN(0x598f30, CDECLCALL, uint32_t, Ritual_HasMonsterInHand, (uint32_t side, uint32_t cardIndex)) {
    Player *player = PLAYER_OF(side);
    uint16_t i = 0;

    if (player->hand_count != 0) {
        do {
            Card *card = &player->hand[i];
            uint16_t kind = (uint16_t)CALL(Card_Kind, card->id);
            uint16_t target = (uint16_t)(*(uint32_t *)(ADDR(Ritual_List) + cardIndex * 4) & 0x1fff);

            if (kind == target && CALL(Card_IsProhibited, card->id, 0xffffffff) == 0) {
                return 1;
            }
            i++;
        } while (i < (uint16_t)player->hand_count);
    }
    return 0;
}

GAME_FN(0x598ff0, CDECLCALL, uint32_t, Ritual_HandLevels, (uint32_t selector, uint32_t match)) {
    Player *player = PLAYER_OF(selector);
    uint16_t target = (uint16_t)match;
    uint32_t sum = 0;
    uint32_t seen = 0;

    if (player->hand_count == 0) {
        return 0;
    }

    for (int32_t i = 0; i < (int32_t)player->hand_count; i++) {
        uint32_t kind = player->hand[i].id;

        if (seen == 0 && kind == target) {
            seen = 1;
        } else {
            sum += CALL(Card_Level, kind) & 0xffff;
            if (kind == target) {
                seen = 1;
            }
        }
    }
    return sum;
}

GAME_FN(0x5990a0, CDECLCALL, uint32_t, Ritual_TableLevels, (uint32_t player)) {
    uint32_t sum = 0;

    for (uint32_t owner = 0; owner < 2; owner++) {
        for (int32_t place_index = 0; place_index < 5; place_index++) {
            if (CALL(Place_CanTribute, player, owner, (uint32_t)place_index) != 0) {
                Place *place = PLACE_OF(owner, place_index);
                if (player == owner || place->face_up) {
                    sum += CALL(Card_Level, place->card.id) & 0xffff;
                }
            }
        }
    }
    return sum;
}

/* more levels than one summon can use */
#define MAX_PAYERS 42

static inline uint32_t Spell_Player(Effect *spell)
{
    return FIELD(uint8_t, spell, 2) & 1;
}

/* can this card be given up, with the rest still able to make up the levels? */
GAME_FN(0x599140, CDECLCALL, uint32_t, Ritual_CanPay, (Effect *spell, uint32_t owner, uint32_t place, uint32_t index))
{
    uint32_t cap = CHAIN_STATE.cost_step & 0xff;
    uint32_t levels_needed = CHAIN_STATE.run_count;
    uint32_t card = 0;

    uint32_t entry = CALL(Ritual_Find, (uint32_t)spell->id);
    uint32_t monster_kind = (&Ritual_List)[entry] & 0x1fff;

    if (place == PLACE_MONSTER) {
        card = PLACE_OF(owner, index)->card.id;

        if (CALL(Place_CanTribute, Spell_Player(spell), owner, index) == 0)
            return 0;
        if (owner != Spell_Player(spell) && !PLACE_OF(owner, index)->face_up)
            return 0;
        if ((int32_t)CALL(Field_FindFreeZone, Spell_Player(spell)) < 0) {
            if (owner != Spell_Player(spell))
                return 0;
            if (CALL(Zone_IsUsable, owner, index) == 0)
                return 0;
        }
    } else if (place == PLACE_HAND) {
        card = PLAYER_OF(owner)->hand[index].id;

        if (owner != Spell_Player(spell))
            return 0;
        if ((int32_t)CALL(Field_FindFreeZone, Spell_Player(spell)) < 0)
            return 0;

        /* the only copy of the ritual's monster has to stay in the hand */
        if ((CALL(Card_Kind, card) & 0xffff) == monster_kind &&
            (int32_t)CALL(Hand_CountKind, owner, CALL(Card_Kind, card)) < 2)
            return 0;
    }

    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
        return 0;

    /* this card alone may already reach the level, as long as it doesn't overshoot by more than the cap */
    if ((int32_t)(CALL(Card_Level, card) & 0xffff) >= (int32_t)levels_needed &&
        (int32_t)(CALL(Card_Level, card) & 0xffff) < (int32_t)(levels_needed + cap))
        return 1;

    if ((int32_t)cap >= (int32_t)(CALL(Card_Level, card) & 0xffff))
        cap = CALL(Card_Level, card) & 0xffff;

    uint32_t level_left = levels_needed - (CALL(Card_Level, card) & 0xffff);

    /* the levels of every other card that could be given up along with this one */
    uint32_t levels[MAX_PAYERS];
    uint32_t count = 0;

    uint32_t payer = Spell_Player(spell);
    if (PLAYERS[payer].hand_count != 0) {
        uint32_t i = 0;
        do {
            if (!(place == PLACE_HAND && index == i)) {
                card = PLAYERS[payer].hand[i].id;
                if ((CALL(Card_Kind, card) & 0xffff) == monster_kind)
                    monster_kind = 0xffffffff;  /* the first copy of the ritual monster adds no level */
                else if (count < MAX_PAYERS)
                    levels[count++] = CALL(Card_Level, card) & 0xffff;
            }
            i++;
            payer = Spell_Player(spell);
        } while (i < PLAYERS[payer].hand_count);
    }

    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t zone = 0; zone < 5; zone++) {
            if (CALL(Place_CanTribute, Spell_Player(spell), side, zone) != 0) {
                uint32_t include = 0;
                if (owner == side) {
                    if (place != PLACE_MONSTER || index != zone)
                        include = 1;
                } else if (PLAYERS[side & 1].places[zone].face_up) {
                    include = 1;
                }
                if (include && count < MAX_PAYERS)
                    levels[count++] = CALL(Card_Level, PLAYERS[side & 1].places[zone].card.id) & 0xffff;
            }
        }
    }

    return CALL(Ritual_LevelsAddUp, (uint32_t)(uintptr_t)levels, count - 1, level_left, cap);
}

/* whether some of the levels in levels[0..last] add up to target, no single one above cap */
GAME_FN(0x599570, CDECLCALL, uint32_t, Ritual_LevelsAddUp,
        (int32_t *levels, int32_t last, int32_t target, int32_t cap))
{
    if (last >= 0) {
        int32_t *entry = levels + last;
        do {
            int32_t level = *entry;
            if (level < target) {
                if (last != 0) {
                    int32_t next_cap = cap;
                    if (level <= cap)
                        next_cap = level;
                    if (CALL(Ritual_LevelsAddUp, levels, last - 1, target - level, next_cap) != 0)
                        return 1;
                }
            } else if (level < target + cap) {
                return 1;
            }
            --last;
            --entry;
        } while (last >= 0);
    }
    return 0;
}

/* a tribute was picked for the ritual: take its level off what the summon still needs */
static void Ritual_PayLevel(uint32_t level)
{
    uint16_t step = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t cost = GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xff;
    int32_t left = (int32_t)(step >> 8) - (int32_t)level;
    GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (left < 0 ? 0 : left & 0xff) << 8 | (step & 0xff);
    uint32_t lowest = (int32_t)level < (int32_t)cost ? level : cost;
    CHAIN_STATE.cost_step ^= (lowest ^ cost) & 0xff;
}

/* the low byte of from, where the player is */
#define SPELL_PLAYER(spell) (*(uint8_t *)((spell) + 2) & 1u)

/* the player clicked a card to pay for a ritual summon */
GAME_FN(0x5995e0, THISCALL, uint32_t, Ritual_ClickTribute, (uint32_t self))
{
    uint32_t spell = (uint32_t)(CHAIN_STATE.links + CHAIN_STATE.count) - sizeof(Effect);
    CALL(Ritual_Find, (self & 0xffff0000u) | ((Effect *)spell)->id);

    if (Command_State & 0x4000u)
        return 0;
    if (Event_Count != 0)
        return 0;

    int32_t zone = (int32_t)CALL(Field_FindFreeZone, SPELL_PLAYER(spell));
    uint32_t mask = PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE;
    if (zone >= 0)
        mask |= PICK_HAND;
    if (CALL(Pick_ClickedOn, mask << 16 | mask) == 0)
        goto done;

    uint32_t place = CURSOR.now.place;
    if (place == PLACE_MONSTER) {
        uint32_t player = CURSOR.now.player;
        uint32_t index = CURSOR.now.index;
        uint32_t card = FIELD(uint16_t, &Place_Card, index * sizeof(Place) + (player & 1) * sizeof(Player)) & 0xfff;
        if (CALL(Ritual_CanPay, spell, player, PLACE_MONSTER, index) == 0)
            goto done;
        if (CALL(Pick_IsConfirmed) == 0)
            goto done;
        Ritual_PayLevel(CALL(Card_Level, card) & 0xffffu);
        CALL(Place_Tribute, CURSOR.now.player, CURSOR.now.index);
    } else if (place == PLACE_HAND) {
        uint32_t owner = SPELL_PLAYER(spell);
        uint32_t player = CURSOR.now.player;
        if (owner != player)
            return 0;
        uint32_t index = CURSOR.now.index;
        uint32_t wordaddr = ADDR(Player_Hand) + 4u * (index + 0x351u * owner);
        uint32_t card = *(uint16_t *)wordaddr & 0xfff;
        if (CALL(Ritual_CanPay, spell, owner, PLACE_HAND, index) == 0)
            goto done;
        if (CALL(Pick_IsConfirmed) == 0)
            goto done;
        Ritual_PayLevel(CALL(Card_Level, card) & 0xffffu);
        uint32_t paid = CALL(Card_At, SPELL_PLAYER(spell), PLACE_HAND, CURSOR.now.index, 0);
        CALL(Hand_SendToGrave, SPELL_PLAYER(spell), paid, 0);
    }
done:
    return (GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xff00) == 0;
}

GAME_FN(0x599840, CDECLCALL, uint32_t, Ritual_LevelsLeft, (void)) {
    return CHAIN_STATE.run_count;
}

GAME_FN(0x599850, CDECLCALL, uint32_t, CanUse_Ritual, (void *query)) {
    if (CALL(Player_CanSpecialSummon, FIELD(uint8_t, query, 2) & 1) == 0)
        return 0;
    if (CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) != 0)
        return 0;

    if ((Ritual_List & 0x1fff) == 0)
        return 0;

    uint32_t *ritual_list = &Ritual_List;
    int idx = 0;
    uint32_t entry;
    for (;;) {
        uint16_t wanted = (uint16_t)CALL(Card_Kind, FIELD(uint16_t, query, 0));
        entry = ritual_list[idx];
        if ((uint16_t)(entry >> 13 & 0x1fff) == wanted)
            break;
        if ((ritual_list[idx + 1] & 0x1fff) == 0)
            return 0;
        idx++;
    }

    if (CALL(Ritual_HasMonsterInHand, FIELD(uint8_t, query, 2) & 1, idx) == 0)
        return 0;

    if ((int32_t)CALL(Field_FindFreeZone, FIELD(uint8_t, query, 2) & 1) < 0) {
        for (int i = 0; i < 5; i++) {
            uint32_t side = FIELD(uint8_t, query, 2) & 1;
            Place *place = PLACE_OF(side, i);
            if (place->card.id != 0) {
                entry = ritual_list[idx];
                *(uint8_t *)&Ask_CostStep = 0xff;
                uint8_t run_step = Ask_RunStep;
                *(uint16_t *)&Ask_RunStep = (uint16_t)(run_step | (((entry >> 26) & 0x3f) << 8));
                if (CALL(Ritual_CanPay, query, FIELD(uint8_t, query, 2) & 1, 0, i) != 0) {
                    if (CALL(Zone_IsUsable, FIELD(uint8_t, query, 2) & 1, i) != 0)
                        return 1;
                }
            }
        }
        return 0;
    }

    entry = ritual_list[idx];
    uint32_t card_id = CALL(Card_FromKind, entry & 0x1fff);
    uint32_t hand_levels = CALL(Ritual_HandLevels, FIELD(uint8_t, query, 2) & 1, card_id);
    uint32_t table_levels = CALL(Ritual_TableLevels, FIELD(uint8_t, query, 2) & 1);
    uint32_t needed = ritual_list[idx] >> 26;
    uint32_t sum = hand_levels + table_levels;
    return (uint32_t)((int32_t)sum >= (int32_t)needed);
}

/* the low byte of from, where the player is */
#define Ritual_SPELL_PLAYER(spell) (*(uint8_t *)&(spell)->from & 1u)

/* a tribute was given up: take its level off what is still needed */
static void Ritual_Ritual_PayLevel(uint32_t level)
{
    int32_t left = (int32_t)Ask_RunCount - (int32_t)level;
    uint32_t cost = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
    uint32_t lowest = (int32_t)level < (int32_t)cost ? level : cost;
    Ask_RunCount = (uint8_t)(left < 0 ? 0 : left);
    GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = (uint8_t)lowest;
}

/* one step of a ritual summon: find the ritual monster in the hand, have the levels
 * paid with cards from the hand or the table, and start the special summon */
GAME_FN(0x5999d0, CDECLCALL, uint16_t, Run_Ritual, (Effect *spell))
{
    if (spell->negated)
        return 0;

    switch (Ask_RunStep) {
    case 0x63:
        CALL(Summon_SpecialAsk, Ritual_SPELL_PLAYER(spell), ADDR(Run_Card), 1u, 1u, PLACE_HAND, Ritual_Picked);
        return 0x62;
    case 0x64: {
        /* look for the ritual's monster in the player's hand */
        uint32_t i = 0;
        uint32_t player = Ritual_SPELL_PLAYER(spell);
        if (PLAYERS[player].hand_count == 0)
            return 0;
        do {
            uint32_t card = *(uint16_t *)&PLAYERS[player].hand[i];
            uint32_t kind = CALL(Card_Kind, card & 0xfff);
            uint32_t entry = CALL(Ritual_Find, (uint32_t)spell->id);
            if ((kind & 0xffff) == ((&Ritual_List)[entry] & 0x1fff)) {
                CALL(Card_Copy, ADDR(Run_Card), (uint32_t)&PLAYERS[Ritual_SPELL_PLAYER(spell)].hand[i]);
                Ritual_Picked = i;
                return 0x63;
            }
            player = Ritual_SPELL_PLAYER(spell);
            i++;
        } while (i < PLAYERS[player].hand_count);
        return 0;
    }
    case 0x78: {
        /* give up a card whose level helps pay: first in the hand, then a monster on the table */
        if (Ask_RunCount == 0)
            return 0x64;

        uint32_t player = Ritual_SPELL_PLAYER(spell);
        uint32_t i = 0;
        if (PLAYERS[player].hand_count != 0) {
            do {
                uint32_t card = PLAYERS[player].hand[i].id;
                if (card != 0 && CALL(Ritual_CanPay, (uint32_t)spell, player, PLACE_HAND, i) != 0) {
                    Ritual_Ritual_PayLevel(CALL(Card_Level, card) & 0xffff);
                    uint32_t paid = CALL(Card_At, Ritual_SPELL_PLAYER(spell), PLACE_HAND, i);
                    CALL(Hand_SendToGrave, Ritual_SPELL_PLAYER(spell), paid, 0u);
                    return 0x78;
                }
                player = Ritual_SPELL_PLAYER(spell);
                i++;
            } while (i < PLAYERS[player].hand_count);
        }

        /* then the five monster places on the table */
        for (uint32_t zone = 0; zone < 5; zone++) {
            uint32_t table_player = Ritual_SPELL_PLAYER(spell);
            uint32_t card = PLAYERS[table_player].places[zone].card.id;
            if (card != 0 && CALL(Ritual_CanPay, (uint32_t)spell, table_player, PLACE_MONSTER, zone) != 0) {
                Ritual_Ritual_PayLevel(CALL(Card_Level, card) & 0xffff);
                CALL(Place_Tribute, Ritual_SPELL_PLAYER(spell), zone);
                return 0x78;
            }
        }
        return 0x78;
    }
    case 0x80: {
        /* how many levels the ritual costs, and whether they can be paid at all */
        Ask_RunCount = 0;
        if (CALL(CanUse_Ritual, (uint32_t)spell, 0u, 0u) == 0)
            return 0;
        int32_t entry = (int32_t)CALL(Ritual_Find, (uint32_t)spell->id);
        if (entry < 0)
            return 0;
        if (CALL(Ritual_HasMonsterInHand, Ritual_SPELL_PLAYER(spell), (uint32_t)entry) == 0)
            return 0;

        uint8_t levels = (uint8_t)(((&Ritual_List)[entry] >> 26) & 0x3f);
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = 0xff;
        Ask_RunCount = levels;

        if ((((Duel_Seats >> 1) & 3u) >> Ritual_SPELL_PLAYER(spell)) & 1u)
            return 0x78;

        CALL(Dialog_SetText, 0xcfu);
        CALL(Dialog_SetKind, DIALOG_RITUAL_LEVELS, (uint32_t)Ask_RunCount);
        return 0x64;
    }
    default:
        Ask_RunStep = 0;
        return 0;
    }
}
