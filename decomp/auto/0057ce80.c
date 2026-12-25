#include "../types/cursor.h"

/* steps the cost state machine on by one state, the state sits in the high byte of the word */
static void NextCostState(void)
{
    uint16_t word = Ask_CostStep;
    uint32_t next = ((((uint32_t)(word >> 8) + 1) & 0xff) << 8) | ((uint32_t)word & 0xff);
    Ask_CostStep = (uint16_t)next;
}

/* the same for the target state machine: its step is the low byte, the count picked so far the high one */
static void NextTargetState(void)
{
    uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    uint32_t next = ((((uint32_t)(word >> 8) + 1) & 0xff) << 8) | ((uint32_t)word & 0xff);
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = (uint16_t)next;
}

/* Skull Lair's cost: banish monsters from the graveyards, as many as its effect can target */
GAME_FN(0x57ce80, CDECLCALL, uint32_t, Cost_SkullLair, (Effect *effect, Effect *cause))
{
    uint32_t step = ((uint32_t)Ask_CostStep >> 8) & 0xff;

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
        step = ((uint32_t)Ask_CostStep >> 8) & 0xff;

        switch (step) {
        case 2: {
            uint32_t player = effect->player;
            uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;
            int32_t most;
            int32_t count;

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
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
                (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) & 0x00ff);
            Ask_CostStep = (uint16_t)((Ask_CostStep & 0x00ff) | 0x0500);
            return 0;
        }

        case 3:
            CALL(Selection_Open, effect->player, 0x23, KIND_SKULL_LAIR, 0);
            NextCostState();
            return 0;

        case 4:
            effect->targets[1] = Dialog_Answer;
            if (CALL(Effect_CountTargets, effect) != 0) {
                GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
                    (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) & 0x00ff);
                NextCostState();
            } else {
                Ask_CostStep = (uint16_t)(Ask_CostStep - 0x100);
            }
            return 0;

        case 5: {
            uint16_t picked = (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8);

            if (picked < Dialog_Answer) {
                uint32_t player = effect->player;
                uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;

                if (computer != 0) {
                    uint32_t card = effect->id;
                    uint32_t side = effect->player;
                    CALL(Cpu_PickCard, side, card, 0);
                } else {
                    uint32_t next = ((uint32_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8) & 0xff) + 1;
                    CALL(Selection_FindIndexByNumber, next);
                }

                {
                    uint32_t entry = CALL(Table_GetEntry, 0);
                    uint32_t side = effect->player;
                    CALL(Grave_Banish, side, entry, 0);
                }

                NextTargetState();
                return 0;
            }
            return 1;
        }

        default:
            return 1;
        }
    } else {
        step = ((uint32_t)Ask_CostStep >> 8) & 0xff;

        if (step == 2) {
            CALL(Dialog_SetText, 0xa4);
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
                (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) & 0x00ff);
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
                uint32_t chosen = ((uint32_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8) & 0xff;
                uint32_t monsters = CALL(Field_CountMonsters, effect->player);
                uint32_t total = chosen + monsters;
                uint32_t found = 0;
                uint32_t row;

                for (row = 0; row < 2; row++) {
                    uint32_t player = row & 1;
                    uint32_t place;

                    for (place = 0; place < 5; place++) {
                        uint32_t offset = player * 0xd44 + place * 0x90;
                        uint32_t word = *(uint32_t *)(ADDR(Place_Card) + offset);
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
                    uint32_t counter = ((uint32_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8) & 0xff;

                    if (counter == 0) {
                        Ask_CostStep = (uint16_t)(Ask_CostStep & 0x00ff);
                        return 0;
                    }

                    effect->targets[1] = (uint16_t)counter;
                    if (CALL(Effect_CountTargets, effect) != 0) {
                        NextCostState();
                    }
                    return 0;
                } else {
                    uint32_t clicked;
                    uint32_t player;
                    uint32_t place;
                    uint32_t offset;
                    uint32_t word;

                    CALL(Hint_WrongTarget);
                    clicked = CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE);
                    if (clicked == 0) {
                        return 0;
                    }

                    player = Cursor_Player & 1;
                    place = Cursor_Index;
                    offset = player * 0xd44 + place * 0x90;
                    word = *(uint32_t *)(ADDR(Place_Card) + offset);
                    if ((word & 0xfff) == 0) {
                        return 0;
                    }

                    if (CALL(Pick_IsConfirmed) == 0) {
                        return 0;
                    }

                    {
                        uint32_t spot_player = Cursor_Player;
                        uint32_t spot_place = Cursor_Index;
                        CALL(Place_BanishBy, effect, spot_player, spot_place, 0);
                    }

                    NextTargetState();
                    return 0;
                }
            }
        }

        if (step == 4) {
            uint32_t counter = ((uint32_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8) & 0xff;
            effect->targets[1] = (uint16_t)counter;
            NextCostState();
            return 0;
        }

        return 1;
    }
}
