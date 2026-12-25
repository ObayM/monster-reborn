#include "../types/duel.h"

typedef struct CardRef {
    uint16_t value; /* 0x00 */
    uint8_t side;   /* 0x02 */
} CardRef;
_Static_assert(offsetof(CardRef, value) == 0 && offsetof(CardRef, side) == 2, "CardRef");

/* can this card be given up, with the rest still able to make up the levels? */
GAME_FN(0x599140, CDECLCALL, uint32_t, Ritual_CanPay, (CardRef *spell, uint32_t owner, uint32_t place, uint32_t index))
{
    uint32_t cap = GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xff;
    uint32_t levels_needed = (uint32_t)GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8;
    uint32_t card = 0;

    uint32_t entry = CALL(Ritual_Find, (uint32_t)spell->value);
    uint32_t monster_kind = FIELD(uint32_t, &Ritual_List, entry * 4) & 0x1fff;

    if (place == PLACE_MONSTER) {
        uint32_t offset = ((owner & 1) * 0xd44) + index * 0x90;

        card = FIELD(uint16_t, &GAME_VAR(uint16_t, ADDR(Place_Card)), offset) & 0xfff;

        if (CALL(Place_CanTribute, (uint32_t)(spell->side & 1), owner, index) == 0) {
            return 0;
        }
        if (owner != (uint32_t)(spell->side & 1)) {
            if ((FIELD(uint8_t, &Place_Flags, offset) & 2) == 0) {
                return 0;
            }
        }
        if ((int32_t)CALL(Field_FindFreeZone, (uint32_t)(spell->side & 1)) < 0) {
            if (owner != (uint32_t)(spell->side & 1)) {
                return 0;
            }
            if (CALL(Zone_IsUsable, owner, index) == 0) {
                return 0;
            }
        }
    } else if (place == PLACE_HAND) {
        uint32_t hand_offset = ((owner & 1) * 0x351) + index;

        card = FIELD(uint16_t, &GAME_VAR(uint16_t, ADDR(Player_Hand)), hand_offset * 4) & 0xfff;

        if (owner != (uint32_t)(spell->side & 1)) {
            return 0;
        }
        if ((int32_t)CALL(Field_FindFreeZone, (uint32_t)(spell->side & 1)) < 0) {
            return 0;
        }

        uint32_t kind = CALL(Card_Kind, card);
        if ((kind & 0xffff) == monster_kind) {
            uint32_t kind2 = CALL(Card_Kind, card);
            if ((int32_t)CALL(Hand_CountKind, owner, kind2) < 2) {
                return 0;
            }
        }
    }

    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP) {
        return 0;
    }

    /* this card alone may already reach the level, as long as it doesn't overshoot by more than the cap */
    uint32_t level = CALL(Card_Level, card) & 0xffff;
    if ((int32_t)level >= (int32_t)levels_needed) {
        uint32_t level2 = CALL(Card_Level, card) & 0xffff;
        if ((int32_t)level2 < (int32_t)(levels_needed + cap)) {
            return 1;
        }
    }

    level = CALL(Card_Level, card) & 0xffff;
    if ((int32_t)cap >= (int32_t)level) {
        cap = CALL(Card_Level, card) & 0xffff;
    }

    uint32_t current_level = CALL(Card_Level, card) & 0xffff;
    uint32_t level_left = levels_needed - current_level;

    /* the levels of every other card that could be given up along with this one */
    uint32_t levels[42];
    uint32_t count = 0;

    uint32_t side = (uint32_t)(spell->side & 1);
    uint32_t hand_count = FIELD(uint8_t, &Player_HandCount, side * 0xd44);
    if (hand_count != 0) {
        uint32_t i = 0;
        do {
            if (!(place == PLACE_HAND && index == i)) {
                card = FIELD(uint16_t, &GAME_VAR(uint16_t, ADDR(Player_Hand)), side * 0xd44 + i * 4) & 0xfff;

                uint32_t kind = CALL(Card_Kind, card);
                if ((kind & 0xffff) == monster_kind) {
                    monster_kind = 0xffffffff;  /* the first copy of the ritual monster adds no level */
                } else if (count < 42) {
                    levels[count] = CALL(Card_Level, card) & 0xffff;
                    count++;
                }
            }

            i++;
            side = (uint32_t)(spell->side & 1);
            hand_count = FIELD(uint8_t, &Player_HandCount, side * 0xd44);
        } while (i < hand_count);
    }

    for (uint32_t spot_owner = 0; spot_owner < 2; spot_owner++) {
        uint32_t offset = 0;
        uint32_t zone = 0;

        do {
            if (CALL(Place_CanTribute, (uint32_t)(spell->side & 1), spot_owner, zone) != 0) {
                uint32_t include = 0;

                if (owner == spot_owner) {
                    if (place != PLACE_MONSTER || index != zone) {
                        include = 1;
                    }
                } else {
                    uint32_t side = spot_owner & 1;
                    if ((FIELD(uint8_t, &Place_Flags, offset + side * 0xd44) & 2) != 0) {
                        include = 1;
                    }
                }

                if (include && count < 42) {
                    uint32_t side = spot_owner & 1;
                    uint16_t raw = FIELD(uint16_t, &GAME_VAR(uint16_t, ADDR(Place_Card)), offset + side * 0xd44);
                    levels[count] = CALL(Card_Level, (uint32_t)(raw & 0xfff)) & 0xffff;
                    count++;
                }
            }

            zone++;
            offset += 0x90;
        } while (offset < 0x2d0);
    }

    return CALL(Ritual_LevelsAddUp, (uint32_t)(uintptr_t)levels, count - 1, level_left, cap);
}
