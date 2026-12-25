#include "../decomp.h"

/* scans five card slots, selects a special card by signed rank, and posts an event when required */
static uint32_t sub_5883c0_failcode(void) {
    return ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0u) ? 0x80u : 0x7fu;
}

/* Widespread Ruin takes the strongest, Fissure the weakest */
GAME_FN(0x5883c0, CDECLCALL, uint16_t, Run_DestroyByAttack, (uint8_t *card)) {
    int32_t best = -1;
    int32_t count = 0;
    uint32_t bestIdx = 0xffffffffu;
    int32_t i;

    if ((FIELD(uint8_t, card, 4) & 4u) != 0u) {
        return 0;
    }

    for (i = 0; i < 5; i++) {
        if (CALL(Effect_IsTarget, (uint32_t)card, 1u - (FIELD(uint8_t, card, 2) & 1u), (uint32_t)i) == 0u) {
            continue;
        }

        {
            int32_t v = (int32_t)CALL(Monster_Attack, 1u - (FIELD(uint8_t, card, 2) & 1u), (uint32_t)i);

            if (v == best) {
                count++;
            } else {
                uint32_t id =
                    CALL(Card_Kind, (uint32_t)FIELD(uint16_t, card, 0)) & 0xffffu;

                if (id == 0x2adu) {
                    if (best < 0 || v > best) {
                        best = v;
                        bestIdx = (uint32_t)i;
                        count = 1;
                    }
                } else if (id == 0x3e9u) {
                    if (best < 0 || v < best) {
                        best = v;
                        bestIdx = (uint32_t)i;
                        count = 1;
                    }
                }
            }
        }
    }

    if (count == 0) {
        return 0;
    }

    if (count > 1) {
        uint32_t g = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);

        if (g == 0x7fu) {
            CALL(Hint_WrongTarget);

            if (CALL(Pick_ClickedOn, 0xe00000u) == 0u) {
                return sub_5883c0_failcode();
            }

            {
                uint32_t a48 = GAME_VAR(uint32_t, Cursor_Place);
                uint32_t a4c = GAME_VAR(uint32_t, Cursor_Index);
                uint32_t a44 = GAME_VAR(uint32_t, Cursor_Player);
                uint32_t sum = a4c + a48;

                if (CALL(Effect_IsTarget, (uint32_t)card, a44, sum) == 0u) {
                    return sub_5883c0_failcode();
                }

                if ((int32_t)CALL(Monster_Attack, a44, sum) != best) {
                    return sub_5883c0_failcode();
                }

                {
                    uint32_t r = CALL(Pick_IsConfirmed);

                    if (r == 0u) {
                        return sub_5883c0_failcode();
                    }

                    {
                        uint32_t b48 = (uint32_t)GAME_VAR(uint8_t, Cursor_Place);
                        uint32_t w44 = (uint32_t)GAME_VAR(uint16_t, Cursor_Player);
                        uint32_t b4c = (uint32_t)GAME_VAR(uint8_t, Cursor_Index);
                        uint32_t high = r & 0xffff0000u;
                        uint32_t p3 = high | (b4c << 8) | b48;
                        uint32_t p2 = w44;
                        uint32_t p1 =
                            high |
                            ((((uint32_t)FIELD(uint16_t, card, 2)) & 1u) << 15) |
                            8u;

                        CALL(Event_Post, p1, p2, p3, 0u);
                    }

                    bestIdx = sum;
                }
            }
        } else if (g == 0x80u) {
            uint32_t bit = (uint32_t)(FIELD(uint8_t, card, 2) & 1u);
            uint32_t v = (uint32_t)GAME_VAR(uint8_t, Duel_Seats);

            if (((((v >> 1) & 3u) >> bit) & 1u) == 0u) {
                CALL(Dialog_SetText, 0x62u);
                return 0x7fu;
            }
        }
    }

    {
        uint32_t dir = 1u - (uint32_t)(FIELD(uint8_t, card, 2) & 1u);
        CALL(Place_DestroyBy, (uint32_t)card, dir, bestIdx);
    }

    return 0;
}
