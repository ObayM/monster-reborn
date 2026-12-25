#include "../decomp.h"

static void AdvanceW8c_57ce80(void)
{
    uint16_t w = GAME_VAR(uint16_t, Ask_CostStep);
    uint32_t v = ((((uint32_t)(w >> 8) + 1u) & 0xffu) << 8) | ((uint32_t)w & 0xffu);
    GAME_VAR(uint16_t, Ask_CostStep) = (uint16_t)v;
}

static void AdvanceW8e_57ce80(void)
{
    uint16_t w = GAME_VAR(uint16_t, Ask_TargetStep);
    uint32_t v = ((((uint32_t)(w >> 8) + 1u) & 0xffu) << 8) | ((uint32_t)w & 0xffu);
    GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)v;
}

/* state machine for card activation/battle handling */
GAME_FN(0x57ce80, CDECLCALL, uint32_t, StateMachine_57ce80, (uint16_t *param_1, uint32_t param_2))
{
    uint32_t state = ((uint32_t)GAME_VAR(uint16_t, Ask_CostStep) >> 8) & 0xffu;

    if (state == 0) {
        if ((param_1[1] & 0x3000u) == 0x1000u) {
            GAME_VAR(uint16_t, Dialog_Answer) = 1;
        } else {
            uint32_t r = CALL(CheckState_583240, param_1, param_2, 0);
            if (r == 2) {
                uint32_t side = (uint32_t)(param_1[1] & 1u);
                uint32_t bit = ((((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u) >> side) & 1u;
                if (bit == 0) {
                    CALL(Dialog_SetText, 0x10e);
                    CALL(Dialog_SetKind, 1, 0);
                } else {
                    GAME_VAR(uint16_t, Dialog_Answer) = 1;
                }
            } else {
                GAME_VAR(uint16_t, Dialog_Answer) = 0;
            }
        }
        AdvanceW8c_57ce80();
        return 0;
    }

    if (state == 1) {
        param_1[3] = GAME_VAR(uint16_t, Dialog_Answer);
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            AdvanceW8c_57ce80();
            return 0;
        }
        return 1;
    }

    if (CALL(Player_HasMark, (uint32_t)(param_1[1] & 1u), 0x60f) == 0) {
        state = ((uint32_t)GAME_VAR(uint16_t, Ask_CostStep) >> 8) & 0xffu;

        switch (state) {
        case 2: {
            uint32_t side = (uint32_t)(param_1[1] & 1u);
            uint32_t bit = ((((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u) >> side) & 1u;
            int32_t edi;
            int32_t esi;

            if (bit == 0) {
                CALL(Dialog_SetText, 0xa4);
                AdvanceW8c_57ce80();
                return 0;
            }

            edi = (int32_t)CALL(Grave_CountMonsters, (uint32_t)(param_1[1] & 1u));
            if (edi <= 12) {
                edi = (int32_t)CALL(Grave_CountMonsters, (uint32_t)(param_1[1] & 1u));
            } else {
                edi = 12;
            }

            esi = edi;
            if (edi > 0) {
                do {
                    param_1[4] = (uint16_t)esi;
                    if (CALL(Effect_CountTargetsOf, param_1, (uint32_t)(1 - (int)(param_1[1] & 1u))) != 0) {
                        break;
                    }
                    esi--;
                } while (esi > 0);
            }

            if (esi == 0) {
                esi = 1;
                if (edi >= esi) {
                    do {
                        param_1[4] = (uint16_t)esi;
                        if (CALL(Effect_CountTargetsOf, param_1, (uint32_t)(param_1[1] & 1u)) != 0) {
                            break;
                        }
                        esi++;
                    } while (esi <= edi);
                }
            }

            GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)esi;
            GAME_VAR(uint16_t, Ask_TargetStep) =
                (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0x00ffu);
            GAME_VAR(uint16_t, Ask_CostStep) =
                (uint16_t)((GAME_VAR(uint16_t, Ask_CostStep) & 0x00ffu) | 0x0500u);
            return 0;
        }

        case 3:
            CALL(Selection_Open, (uint32_t)(param_1[1] & 1u), 0x23, 0x5fc, 0);
            AdvanceW8c_57ce80();
            return 0;

        case 4:
            param_1[4] = GAME_VAR(uint16_t, Dialog_Answer);
            if (CALL(Effect_CountTargets, param_1) != 0) {
                GAME_VAR(uint16_t, Ask_TargetStep) =
                    (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0x00ffu);
                AdvanceW8c_57ce80();
            } else {
                GAME_VAR(uint16_t, Ask_CostStep) =
                    (uint16_t)(GAME_VAR(uint16_t, Ask_CostStep) - 0x100u);
            }
            return 0;

        case 5: {
            uint16_t counter = (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) >> 8);

            if (counter < GAME_VAR(uint16_t, Dialog_Answer)) {
                uint32_t side = (uint32_t)(param_1[1] & 1u);
                uint32_t bit = ((((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u) >> side) & 1u;

                if (bit != 0) {
                    uint32_t card0 = (uint32_t)param_1[0];
                    uint32_t side2 = (uint32_t)(param_1[1] & 1u);
                    CALL(Cpu_PickCard, side2, card0, 0);
                } else {
                    uint32_t next = ((uint32_t)(GAME_VAR(uint16_t, Ask_TargetStep) >> 8) & 0xffu) + 1u;
                    CALL(FindEntryByHighByte_40ccb0, next);
                }

                {
                    uint32_t entry = CALL(Table_GetEntry, 0);
                    uint32_t side2 = (uint32_t)(param_1[1] & 1u);
                    CALL(Grave_Banish, side2, entry, 0);
                }

                AdvanceW8e_57ce80();
                return 0;
            }
            return 1;
        }

        default:
            return 1;
        }
    } else {
        state = ((uint32_t)GAME_VAR(uint16_t, Ask_CostStep) >> 8) & 0xffu;

        if (state == 2) {
            CALL(Dialog_SetText, 0xa4);
            GAME_VAR(uint16_t, Ask_TargetStep) =
                (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0x00ffu);
            AdvanceW8c_57ce80();
            return 0;
        }

        if (state == 3) {
            uint32_t count = CALL(Field_CountMonsters, (uint32_t)(param_1[1] & 1u));
            if (count == 0) {
                AdvanceW8c_57ce80();
                return 0;
            }

            {
                uint32_t base = ((uint32_t)GAME_VAR(uint16_t, Ask_TargetStep) >> 8) & 0xffu;
                uint32_t count2 = CALL(Field_CountMonsters, (uint32_t)(param_1[1] & 1u));
                uint32_t sum = base + count2;
                uint32_t found = 0;
                uint32_t outer;

                for (outer = 0; outer < 2u; outer++) {
                    uint32_t bank = outer & 1u;
                    uint32_t inner;

                    for (inner = 0; inner < 5u; inner++) {
                        uint32_t offset = bank * 0xd44u + inner * 0x90u;
                        uint32_t raw = *(uint32_t *)(Place_Card + offset);
                        uint32_t value = raw & 0xfffu;
                        uint32_t r1;
                        uint32_t r2;

                        if (value == 0) {
                            continue;
                        }

                        r1 = CALL(Card_Level, value) & 0xffffu;
                        if ((int32_t)r1 <= (int32_t)base) {
                            continue;
                        }

                        r2 = CALL(Card_Level, value) & 0xffffu;
                        if ((int32_t)r2 <= (int32_t)sum) {
                            found = 1;
                            break;
                        }
                    }
                }

                if (found == 0) {
                    AdvanceW8c_57ce80();
                    return 0;
                }

                if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0) {
                    uint32_t counter = ((uint32_t)GAME_VAR(uint16_t, Ask_TargetStep) >> 8) & 0xffu;

                    if (counter == 0) {
                        GAME_VAR(uint16_t, Ask_CostStep) =
                            (uint16_t)(GAME_VAR(uint16_t, Ask_CostStep) & 0x00ffu);
                        return 0;
                    }

                    param_1[4] = (uint16_t)counter;
                    if (CALL(Effect_CountTargets, param_1) != 0) {
                        AdvanceW8c_57ce80();
                    }
                    return 0;
                } else {
                    uint32_t r;
                    uint32_t bank;
                    uint32_t row;
                    uint32_t offset;
                    uint32_t raw;

                    CALL(Hint_WrongTarget);
                    r = CALL(Pick_ClickedOn, 0xf0);
                    if (r == 0) {
                        return 0;
                    }

                    bank = GAME_VAR(uint32_t, Cursor_Player) & 1u;
                    row = GAME_VAR(uint32_t, Cursor_Index);
                    offset = bank * 0xd44u + row * 0x90u;
                    raw = *(uint32_t *)(Place_Card + offset);
                    if ((raw & 0xfffu) == 0) {
                        return 0;
                    }

                    if (CALL(Pick_IsConfirmed) == 0) {
                        return 0;
                    }

                    {
                        uint32_t a44 = GAME_VAR(uint32_t, Cursor_Player);
                        uint32_t a4c = GAME_VAR(uint32_t, Cursor_Index);
                        CALL(Place_BanishBy, param_1, a44, a4c, 0);
                    }

                    AdvanceW8e_57ce80();
                    return 0;
                }
            }
        }

        if (state == 4) {
            uint32_t counter = ((uint32_t)GAME_VAR(uint16_t, Ask_TargetStep) >> 8) & 0xffu;
            param_1[4] = (uint16_t)counter;
            AdvanceW8c_57ce80();
            return 0;
        }

        return 1;
    }
}
