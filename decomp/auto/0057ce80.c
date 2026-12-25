#include "../types/cursor.h"

/* Ask_TargetStep read whole: the step of the target dialog below, the count picked so far above */
#define TARGET_STATE GAME_VAR(uint16_t, ADDR(Ask_TargetStep))

/* steps the cost state machine on by one state, the state sits in the high byte of the word */
static void NextCostState(void)
{
    uint16_t word = Ask_CostStep;
    Ask_CostStep = (uint16_t)((((word >> 8) + 1) & 0xff) << 8 | (word & 0xff));
}

/* one more monster banished */
static void CountBanished(void)
{
    uint16_t word = TARGET_STATE;
    TARGET_STATE = (uint16_t)((((word >> 8) + 1) & 0xff) << 8 | (word & 0xff));
}

/* Skull Lair's cost: banish monsters from the graveyards, as many as its effect can target */
GAME_FN(0x57ce80, CDECLCALL, uint32_t, Cost_SkullLair, (Effect *effect, Effect *cause))
{
    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        if (effect->part == 1) {
            Dialog_Answer = 1;
        } else {
            uint32_t can = CALL(CanUse_SkullLair, effect, cause, 0);
            if (can == 2) {
                uint32_t player = effect->player;
                uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;
                if (computer == 0) {
                    CALL(Dialog_SetText, 0x10e);
                    CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                } else {
                    Dialog_Answer = 1;
                }
            } else {
                Dialog_Answer = 0;
            }
        }
        NextCostState();
        return 0;
    }

    if (step == 1) {
        effect->targets[0] = Dialog_Answer;
        if (Dialog_Answer != 0) {
            NextCostState();
            return 0;
        }
        return 1;
    }

    if (CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION) == 0) {
        step = Ask_CostStep >> 8;

        switch (step) {
        case 2: {
            int32_t most;
            int32_t count;
            uint32_t player = effect->player;
            uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;

            if (computer == 0) {
                CALL(Dialog_SetText, 0xa4);
                NextCostState();
                return 0;
            }

            most = CALL(Grave_CountMonsters, effect->player);
            if (most <= 12) {
                most = CALL(Grave_CountMonsters, effect->player);
            } else {
                most = 12;
            }

            count = most;
            if (most > 0) {
                do {
                    effect->targets[1] = (uint16_t)count;
                    if (CALL(Effect_CountTargetsOf, effect, (uint32_t)(1 - effect->player)) != 0) {
                        break;
                    }
                    count--;
                } while (count > 0);
            }

            if (count == 0) {
                count = 1;
                if (most >= count) {
                    do {
                        effect->targets[1] = (uint16_t)count;
                        if (CALL(Effect_CountTargetsOf, effect, effect->player) != 0) {
                            break;
                        }
                        count++;
                    } while (count <= most);
                }
            }

            Dialog_Answer = (uint16_t)count;
            TARGET_STATE &= 0xff;
            Ask_CostStep = (uint16_t)((Ask_CostStep & 0xff) | 0x500);
            return 0;
        }

        case 3:
            CALL(Selection_Open, effect->player, 0x23, KIND_SKULL_LAIR, 0);
            NextCostState();
            return 0;

        case 4:
            effect->targets[1] = Dialog_Answer;
            if (CALL(Effect_CountTargets, effect) != 0) {
                TARGET_STATE &= 0xff;
                NextCostState();
            } else {
                Ask_CostStep = (uint16_t)(Ask_CostStep - 0x100);
            }
            return 0;

        case 5:
            if ((TARGET_STATE >> 8) < Dialog_Answer) {
                uint32_t player = effect->player;
                uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;

                if (computer != 0) {
                    uint32_t card = effect->id;
                    CALL(Cpu_PickCard, effect->player, card, 0);
                } else {
                    CALL(Selection_FindIndexByNumber, (TARGET_STATE >> 8) + 1);
                }

                uint32_t entry = CALL(Table_GetEntry, 0);
                CALL(Grave_Banish, effect->player, (uint32_t *)entry, 0);
                CountBanished();
                return 0;
            }
            return 1;

        default:
            return 1;
        }
    } else {
        step = Ask_CostStep >> 8;

        if (step == 2) {
            CALL(Dialog_SetText, 0xa4);
            TARGET_STATE &= 0xff;
            NextCostState();
            return 0;
        }

        if (step == 3) {
            uint32_t count = CALL(Field_CountMonsters, effect->player);
            if (count == 0) {
                NextCostState();
                return 0;
            }

            {
                uint32_t chosen = TARGET_STATE >> 8;
                uint32_t monsters = CALL(Field_CountMonsters, effect->player);
                uint32_t total = chosen + monsters;
                uint32_t found = 0;
                uint32_t row;

                for (row = 0; row < 2; row++) {
                    uint32_t player = row & 1;
                    uint32_t place;

                    for (place = 0; place < 5; place++) {
                        Place *monster = (Place *)(ADDR(Place_Card) + player * sizeof(Player) + place * sizeof(Place));
                        uint32_t word = monster->card.word;
                        uint32_t id = word & 0xfff;
                        uint32_t level;
                        uint32_t level2;

                        if (id == 0) {
                            continue;
                        }

                        level = CALL(Card_Level, id) & 0xffff;
                        if ((int32_t)level <= (int32_t)chosen) {
                            continue;
                        }

                        level2 = CALL(Card_Level, id) & 0xffff;
                        if ((int32_t)level2 <= (int32_t)total) {
                            found = 1;
                            break;
                        }
                    }
                }

                if (found == 0) {
                    NextCostState();
                    return 0;
                }

                if ((Input_Pressed & INPUT_CANCEL) != 0) {
                    uint32_t counter = TARGET_STATE >> 8;

                    if (counter == 0) {
                        Ask_CostStep = (uint16_t)(Ask_CostStep & 0xff);
                        return 0;
                    }

                    effect->targets[1] = (uint16_t)counter;
                    if (CALL(Effect_CountTargets, effect) != 0) {
                        NextCostState();
                    }
                    return 0;
                } else {
                    CALL(Hint_WrongTarget);
                    if (CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0)
                        return 0;
                    uint32_t player = Cursor_Player & 1;
                    uint32_t zone = Cursor_Index;
                    uint32_t offset = player * sizeof(Player) + zone * sizeof(Place);
                    Place *clicked = (Place *)(ADDR(Place_Card) + offset);
                    if (clicked->card.id == 0)
                        return 0;

                    if (CALL(Pick_IsConfirmed) == 0) {
                        return 0;
                    }

                    uint32_t spot_player = Cursor_Player;
                    uint32_t spot_place = Cursor_Index;
                    CALL(Place_BanishBy, effect, spot_player, spot_place, 0);

                    CountBanished();
                    return 0;
                }
            }
        }

        if (step == 4) {
            uint32_t counter = TARGET_STATE >> 8;
            effect->targets[1] = (uint16_t)counter;
            NextCostState();
            return 0;
        }

        return 1;
    }
}
