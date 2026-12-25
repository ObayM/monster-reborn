#include "../types/events.h"

/* targets[0] and [1] count the monsters each player got back, targets[2] and [3] are the places summoned into */
#define RETURNED(player) (effect->targets[player])
#define FILLED(player) (effect->targets[(player) + 2])
#define HAND_COUNT(player) GAME_VAR(uint8_t, ADDR(Player_HandCount) + (player) * sizeof(Player))
/* Ask_RunStep and Ask_RunCount as one word */
#define RUN_WORD GAME_VAR(uint16_t, ADDR(Ask_RunStep))

/* Major Riot: return the monsters to hand, then give each player summons for what came back. */
GAME_FN(0x58bb10, CDECLCALL, uint16_t, Run_MajorRiot, (Effect *effect)) {
    uint16_t word = RUN_WORD;
    uint32_t player = (uint32_t)(Duel_Phase & 1) ^ (uint32_t)(word >> 8);     /* the turn player first */

    switch (word & 0xff) {
    case 0x77:      /* shuffle what was set */
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t side = (uint32_t)(Duel_Phase & 1) ^ i;
            CALL(Field_ShuffleSetMonsters, side, FILLED(side));
        }
        CALL(Trigger_Release);
        break;

    case 0x78: {    /* on to the other player */
        uint32_t shown = CALL(Player_HandIsShown, player);
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, shown);

        uint16_t old = RUN_WORD;
        uint16_t next = ((old & 0xff00u) + 0x100u) ^ (old & 0xffu);
        RUN_WORD = next;
        return ((next & 0xff00u) < 0x200u ? 7u : 0u) + 0x77u;
    }

    case 0x7b: {    /* summon the card that was picked */
        uint32_t index = Question_Result;
        uint32_t card = ADDR(Player_Hand) + (index + (player & 1) * (sizeof(Player) / 4)) * 4;
        CALL(Summon_Special, player, card, 0, 1, 0, PLACE_HAND, index);

        uint8_t zone = (uint8_t)CALL(Field_FindFreeZone, player);
        uint16_t zones = FILLED(player);
        FILLED(player) = zones | (uint16_t)(1u << (zone & 0x1fu));

        uint16_t remaining = RETURNED(player);
        RETURNED(player) = remaining - 1;
        return (RETURNED(player) != 0 ? 4u : 0u) + 0x78u;
    }

    case 0x7c:
        CALL(Question_HandCard, player, effect->id);
        return 0x7b;

    case 0x7d:
        CALL(Question_YesNo, player, KIND_MAJOR_RIOT);
        return 0x7c;

    case 0x7e:      /* how many of them can this player summon back */
        if (RETURNED(player) != 0) {
            uint32_t owner = player & 1;
            uint32_t choices = 0;
            for (int32_t i = 0; i < HAND_COUNT(owner); i++) {
                uint16_t id = GAME_VAR(uint16_t, ADDR(Player_Hand) + owner * sizeof(Player) + i * 4) & 0xfff;
                int32_t monster = (int32_t)CALL(Card_IsMonster, id);
                if (monster != 0) {
                    uint16_t level = (uint16_t)CALL(Card_Level, id);
                    if (level < 5) {
                        /* a bit for each player who may summon */
                        uint32_t may_summon = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
                        if (((may_summon >> (player & 0x1fu)) & 1) != 0) {
                            monster = (int32_t)CALL(Card_IsSpecialSummonOnly, id);
                            if (monster == 0)
                                choices++;
                        }
                    }
                }
            }

            uint32_t count = choices;
            int32_t free_zones = (int32_t)CALL(Field_CountFreeZones, player);
            if (free_zones <= (int32_t)count)
                count = CALL(Field_CountFreeZones, player);

            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 1);
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_SHUFFLE_HAND, 1);

            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            if (((((seats >> 1) & 3) >> (player & 0x1fu)) & 1) != 0)      /* the computer plays this one */
                CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 0x3c, 0, 0);

            uint32_t limited = RETURNED(player);
            uint16_t current = RETURNED(player);
            if ((int32_t)count < current)
                limited = count;
            RETURNED(player) = limited;

            if ((uint16_t)limited != 0)
                return 0x7d;
        }
        return 0x78;

    case 0x7f: {    /* note who may summon at all, in the byte after Ask_CostStep's */
        RUN_WORD &= 0xff;

        uint8_t can_summon0 = (uint8_t)CALL(Player_CanSpecialSummon, 0);
        uint16_t can_summon1 = (uint16_t)CALL(Player_CanSpecialSummon, 1);

        uint8_t low = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint16_t cost = Ask_CostStep;
        uint16_t high = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

        uint16_t packed = ((uint16_t)(can_summon0 ^ low) ^ cost) | (uint16_t)((can_summon1 & 0x7f) << 1);
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = ((uint32_t)high << 16) | packed;

        CALL(Trigger_Hold);
        return 0x7e;
    }

    case 0x80:      /* every monster goes back to its hand, count the real ones for their owners */
        if ((FIELD(uint8_t, effect, 4) & 4) == 0) {     /* not negated */
            FIELD(uint16_t, effect, 8) = 0;
            FIELD(uint16_t, effect, 6) = 0;
            FIELD(uint16_t, effect, 12) = 0;
            FIELD(uint16_t, effect, 10) = 0;

            uint32_t returned = CALL(Field_ReturnToHandBy, effect, 0x1f001f);
            for (uint32_t side = 0; side < 2; side++) {
                int32_t offset = 0;
                int32_t bit = side << 4;
                do {
                    if ((returned & (1u << (bit & 0x1f))) != 0) {
                        uint32_t card = ADDR(Place_Card) + (side & 1) * sizeof(Player) + offset;
                        uint32_t id = GAME_VAR(uint32_t, card) & 0xfff;
                        int32_t monster = (int32_t)CALL(Card_IsMonster, id);
                        if (monster != 0) {
                            uint16_t kind = (uint16_t)CALL(Card_Kind, id);
                            int32_t countable;
                            if (kind < KIND_INSECT_MONSTER_TOKEN) {
                                countable = 1;
                            } else {
                                kind = (uint16_t)CALL(Card_Kind, id);
                                countable = kind > KIND_SLIME_TOKEN;
                            }

                            if (countable) {
                                int32_t fusion = (int32_t)CALL(Card_IsFusion, id);
                                if (fusion == 0) {
                                    uint32_t owner = (GAME_VAR(uint32_t, card) >> 12) & 1;
                                    RETURNED(owner)++;
                                }
                            }
                        }
                    }

                    offset += sizeof(Place);
                    bit += 1;
                } while (offset < 5 * (int32_t)sizeof(Place));
            }
            return 0x7f;
        }
        break;
    }

    return 0;
}
