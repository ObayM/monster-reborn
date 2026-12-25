#include "../types/duel.h"

/* Major Riot: return the monsters to hand, then give each player summons for what came back. */
GAME_FN(0x58bb10, CDECLCALL, uint16_t, Run_MajorRiot, (Effect *effect)) {
    uint16_t run_state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t player = (uint32_t)(Duel_Phase & 1u) ^ (uint32_t)(run_state >> 8);

    switch (run_state & 0xffu) {
    case 0x77: {
        uint32_t i;
        for (i = 0; i < 2; i++) {
            uint32_t side = (uint32_t)(Duel_Phase & 1u) ^ i;
            CALL(Field_ShuffleSetMonsters, side, (uint32_t)FIELD(uint16_t, effect, (side + 5u) * 2u));
        }
        CALL(Trigger_Release);
        break;
    }

    case 0x78: {
        uint32_t shown = CALL(Player_HandIsShown, player);
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, shown);

        uint16_t old_state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint32_t advanced = ((uint32_t)(old_state & 0xff00u) + 0x100u)
                          ^ (uint32_t)(old_state & 0xffu);
        uint16_t new_state = (uint16_t)advanced;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = new_state;

        return ((new_state & 0xff00u) < 0x200u ? 7u : 0u) + 0x77u;
    }

    case 0x7b: {
        uint32_t hand_index = Question_Result;
        uint32_t owner = player & 1u;
        uint32_t card_addr = ADDR(Player_Hand) + (hand_index + owner * 0x351u) * 4u;

        CALL(Summon_Special, player, card_addr, 0u, 1u, 0u, PLACE_HAND, hand_index);

        uint8_t zone = (uint8_t)CALL(Field_FindFreeZone, player);
        uint16_t zone_mask = FIELD(uint16_t, effect, (player + 5u) * 2u);
        zone_mask = (uint16_t)(zone_mask | (uint16_t)(1u << (zone & 0x1fu)));
        FIELD(uint16_t, effect, (player + 5u) * 2u) = zone_mask;

        uint16_t remaining = FIELD(uint16_t, effect, (player + 3u) * 2u);
        remaining = (uint16_t)(remaining + 0xffffu);
        FIELD(uint16_t, effect, (player + 3u) * 2u) = remaining;

        return (FIELD(uint16_t, effect, (player + 3u) * 2u) != 0 ? 4u : 0u) + 0x78u;
    }

    case 0x7c:
        CALL(Question_HandCard, player, (uint32_t)FIELD(uint16_t, effect, 0));
        return 0x7bu;

    case 0x7d:
        CALL(Question_YesNo, player, KIND_MAJOR_RIOT);
        return 0x7cu;

    case 0x7e: {
        if (FIELD(uint16_t, effect, (player + 3u) * 2u) != 0) {
            uint32_t owner = player & 1u;
            int32_t i = 0;
            uint32_t choices = 0;

            if (GAME_VAR(uint8_t, ADDR(Player_HandCount) + owner * 0xd44u) != 0) {
                do {
                    uint16_t kind = (uint16_t)(
                        GAME_VAR(uint16_t, ADDR(Player_Hand) + owner * 0xd44u + (uint32_t)i * 4u) & 0xfffu
                    );
                    int32_t monster = (int32_t)CALL(Card_IsMonster, (uint32_t)kind);

                    if (monster != 0) {
                        uint16_t level = (uint16_t)CALL(Card_Level, (uint32_t)kind);
                        if (level < 5u) {
                            uint32_t summon_flags = (uint32_t)GAME_VAR(uint8_t, ADDR(Ask_CostStep));
                            if (((summon_flags >> (player & 0x1fu)) & 1u) != 0) {
                                monster = (int32_t)CALL(Card_IsSpecialSummonOnly, (uint32_t)kind);
                                if (monster == 0) {
                                    choices++;
                                }
                            }
                        }
                    }

                    i++;
                } while (i < (int32_t)(uint32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + owner * 0xd44u));
            }

            uint32_t count = choices;
            int32_t free_zones = (int32_t)CALL(Field_CountFreeZones, player);
            if (free_zones <= (int32_t)count) {
                count = CALL(Field_CountFreeZones, player);
            }

            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 1u);
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_SHUFFLE_HAND, 1u);

            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            if (((((seats >> 1) & 3u) >> (player & 0x1fu)) & 1u) != 0) {
                uint32_t event = (player != 0) ? 0x80f1u : 0x00f1u;
                CALL(Event_Post, event, 0x3cu, 0u, 0u);
            }

            uint32_t limited = FIELD(uint16_t, effect, (player + 3u) * 2u);
            uint16_t current = FIELD(uint16_t, effect, (player + 3u) * 2u);
            if ((int32_t)count < (int32_t)(uint32_t)current) {
                limited = count;
            }
            FIELD(uint16_t, effect, (player + 3u) * 2u) = (uint16_t)limited;

            if ((uint16_t)limited != 0) {
                return 0x7du;
            }
        }
        return 0x78u;
    }

    case 0x7f: {
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) =
            (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xffu);

        uint8_t can_summon0 = (uint8_t)CALL(Player_CanSpecialSummon, 0u);
        uint16_t can_summon1 = (uint16_t)CALL(Player_CanSpecialSummon, 1u);

        uint8_t cost_byte = GAME_VAR(uint8_t, ADDR(Ask_CostStep));
        uint16_t cost_state = Ask_CostStep;
        uint16_t target_state = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

        uint16_t packed = (uint16_t)(
            ((uint16_t)(can_summon0 ^ cost_byte) ^ cost_state)
            | (uint16_t)((can_summon1 & 0x7fu) << 1)
        );
        GAME_VAR(uint32_t, ADDR(Ask_CostStep)) = ((uint32_t)target_state << 16) | (uint32_t)packed;

        CALL(Trigger_Hold);
        return 0x7eu;
    }

    case 0x80: {
        if ((FIELD(uint8_t, effect, 4) & 4u) == 0) {
            FIELD(uint16_t, effect, 8) = 0;
            FIELD(uint16_t, effect, 6) = 0;
            FIELD(uint16_t, effect, 12) = 0;
            FIELD(uint16_t, effect, 10) = 0;

            uint32_t returned = CALL(Field_ReturnToHandBy, effect, 0x1f001fu);
            uint32_t side;

            for (side = 0; side < 2; side++) {
                int32_t offset = 0;
                int32_t bit = (int32_t)(side << 4);

                do {
                    if ((returned & (1u << ((uint32_t)bit & 0x1fu))) != 0) {
                        uint32_t card_addr = ADDR(Place_Card) + (side & 1u) * 0xd44u + (uint32_t)offset;
                        uint32_t kind = GAME_VAR(uint32_t, card_addr) & 0xfffu;
                        int32_t monster = (int32_t)CALL(Card_IsMonster, kind);

                        if (monster != 0) {
                            uint16_t card_kind = (uint16_t)CALL(Card_Kind, kind);
                            int32_t countable;
                            if (card_kind < (uint32_t)KIND_INSECT_MONSTER_TOKEN) {
                                countable = 1;
                            } else {
                                card_kind = (uint16_t)CALL(Card_Kind, kind);
                                countable = card_kind > (uint32_t)KIND_SLIME_TOKEN;
                            }

                            if (countable) {
                                int32_t fusion = (int32_t)CALL(Card_IsFusion, kind);
                                if (fusion == 0) {
                                    uint32_t card_word = GAME_VAR(uint32_t, card_addr);
                                    uint32_t owner = (card_word >> 12) & 1u;
                                    uint16_t count = FIELD(uint16_t, effect, (owner + 3u) * 2u);
                                    FIELD(uint16_t, effect, (owner + 3u) * 2u) =
                                        (uint16_t)(count + 1u);
                                }
                            }
                        }
                    }

                    offset += 0x90;
                    bit += 1;
                } while (offset < 0x2d0);
            }

            return 0x7fu;
        }
        break;
    }
    }

    return 0;
}
