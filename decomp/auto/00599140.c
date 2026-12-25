#include "../types/chain.h"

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
