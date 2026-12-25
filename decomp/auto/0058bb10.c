#include "../decomp.h"

/* state-machine step on a two-channel object; returns the next state byte or 0 */
GAME_FN(0x58bb10, CDECLCALL, uint16_t, sub_58bb10, (uint8_t *param_1)) {
    uint32_t uVar7 = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1u)
                   ^ (uint32_t)(GAME_VAR(uint16_t, Ask_RunStep) >> 8);

    switch (GAME_VAR(uint16_t, Ask_RunStep) & 0xffu) {
    case 0x77: {
        uint32_t i;
        for (i = 0; i < 2; i++) {
            uint32_t idx = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1u) ^ i;
            CALL(Field_ShuffleSetMonsters, idx, (uint32_t)FIELD(uint16_t, param_1, (idx + 5u) * 2u));
        }
        CALL(Trigger_Release);
        break;
    }

    case 0x78: {
        uint32_t uVar6 = CALL(Player_HandIsShown, uVar7);
        CALL(Player_ChangeFlag, uVar7, 3u, uVar6);

        uint16_t oldst = GAME_VAR(uint16_t, Ask_RunStep);
        uint32_t tmp = ((uint32_t)(oldst & 0xff00u) + 0x100u)
                     ^ (uint32_t)(oldst & 0xffu);
        uint16_t newst = (uint16_t)tmp;
        GAME_VAR(uint16_t, Ask_RunStep) = newst;

        return ((newst & 0xff00u) < 0x200u ? 7u : 0u) + 0x77u;
    }

    case 0x7b: {
        uint32_t idx = GAME_VAR(uint16_t, Question_Result);
        uint32_t ch = uVar7 & 1u;
        uint32_t rec_addr = Player_Hand + (idx + ch * 0x351u) * 4u;

        CALL(Summon_Special, uVar7, rec_addr, 0u, 1u, 0u, 0xbu, idx);

        uint8_t bVar1 = (uint8_t)CALL(Field_FindFreeZone, uVar7);
        uint16_t flg = FIELD(uint16_t, param_1, (uVar7 + 5u) * 2u);
        flg = (uint16_t)(flg | (uint16_t)(1u << (bVar1 & 0x1fu)));
        FIELD(uint16_t, param_1, (uVar7 + 5u) * 2u) = flg;

        uint16_t cnt = FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u);
        cnt = (uint16_t)(cnt + 0xffffu);
        FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u) = cnt;

        return (FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u) != 0 ? 4u : 0u) + 0x78u;
    }

    case 0x7c:
        CALL(Question_HandCard, uVar7, (uint32_t)FIELD(uint16_t, param_1, 0));
        return 0x7bu;

    case 0x7d:
        CALL(Question_YesNo, uVar7, 0x47du);
        return 0x7cu;

    case 0x7e: {
        if (FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u) != 0) {
            uint32_t ch = uVar7 & 1u;
            int32_t iVar8 = 0;
            uint32_t uStack_8 = 0;

            if (GAME_VAR(uint8_t, Player_HandCount + ch * 0xd44u) != 0) {
                do {
                    uint16_t uVar2 = (uint16_t)(
                        GAME_VAR(uint16_t, Player_Hand + ch * 0xd44u + (uint32_t)iVar8 * 4u) & 0xfffu
                    );
                    int32_t iVar9 = (int32_t)CALL(Card_IsMonster, (uint32_t)uVar2);

                    if (iVar9 != 0) {
                        uint16_t uVar3 = (uint16_t)CALL(Card_Level, (uint32_t)uVar2);
                        if (uVar3 < 5u) {
                            uint32_t g = (uint32_t)GAME_VAR(uint8_t, Ask_CostStep);
                            if (((g >> (uVar7 & 0x1fu)) & 1u) != 0) {
                                iVar9 = (int32_t)CALL(Card_IsSpecialSummonOnly, (uint32_t)uVar2);
                                if (iVar9 == 0) {
                                    uStack_8++;
                                }
                            }
                        }
                    }

                    iVar8++;
                } while (iVar8 < (int32_t)(uint32_t)GAME_VAR(uint8_t, Player_HandCount + ch * 0xd44u));
            }

            uint32_t uVar10 = uStack_8;
            int32_t t = (int32_t)CALL(Field_CountFreeZones, uVar7);
            if (t <= (int32_t)uVar10) {
                uVar10 = CALL(Field_CountFreeZones, uVar7);
            }

            CALL(Player_ChangeFlag, uVar7, 3u, 1u);
            CALL(Player_ChangeFlag, uVar7, 4u, 1u);

            uint32_t g2 = GAME_VAR(uint32_t, Duel_Seats);
            if (((((g2 >> 1) & 3u) >> (uVar7 & 0x1fu)) & 1u) != 0) {
                uint32_t arg1 = (uVar7 != 0) ? 0x80f1u : 0x00f1u;
                CALL(Event_Post, arg1, 0x3cu, 0u, 0u);
            }

            uint32_t uVar5 = (uint32_t)FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u);
            uint16_t cur = FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u);
            if ((int32_t)uVar10 < (int32_t)(uint32_t)cur) {
                uVar5 = uVar10;
            }
            FIELD(uint16_t, param_1, (uVar7 + 3u) * 2u) = (uint16_t)uVar5;

            if ((uint16_t)uVar5 != 0) {
                return 0x7du;
            }
        }
        return 0x78u;
    }

    case 0x7f: {
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_RunStep) & 0xffu);

        uint8_t bVar1 = (uint8_t)CALL(Player_CanSpecialSummon, 0u);
        uint16_t uVar2 = (uint16_t)CALL(Player_CanSpecialSummon, 1u);

        uint8_t db = GAME_VAR(uint8_t, Ask_CostStep);
        uint16_t w = GAME_VAR(uint16_t, Ask_CostStep);
        uint16_t hi = GAME_VAR(uint16_t, Ask_TargetStep);

        uint16_t lo = (uint16_t)(
            ((uint16_t)(bVar1 ^ db) ^ w)
            | (uint16_t)((uVar2 & 0x7fu) << 1)
        );
        GAME_VAR(uint32_t, Ask_CostStep) = ((uint32_t)hi << 16) | (uint32_t)lo;

        CALL(Trigger_Hold);
        return 0x7eu;
    }

    case 0x80: {
        if ((FIELD(uint8_t, param_1, 4) & 4u) == 0) {
            FIELD(uint16_t, param_1, 8)  = 0;
            FIELD(uint16_t, param_1, 6)  = 0;
            FIELD(uint16_t, param_1, 12) = 0;
            FIELD(uint16_t, param_1, 10) = 0;

            uint32_t mask = CALL(Field_ReturnToHandBy, param_1, 0x1f001fu);
            uint32_t ch;

            for (ch = 0; ch < 2; ch++) {
                int32_t off = 0;
                int32_t bit = (int32_t)(ch << 4);

                do {
                    if ((mask & (1u << ((uint32_t)bit & 0x1fu))) != 0) {
                        uint32_t addr = Place_Card + (ch & 1u) * 0xd44u + (uint32_t)off;
                        uint32_t uVar10 = GAME_VAR(uint32_t, addr) & 0xfffu;
                        int32_t iVar4 = (int32_t)CALL(Card_IsMonster, uVar10);

                        if (iVar4 != 0) {
                            uint16_t uVar2 = (uint16_t)CALL(Card_Kind, uVar10);
                            int cond;
                            if (uVar2 < 0x780u) {
                                cond = 1;
                            } else {
                                uVar2 = (uint16_t)CALL(Card_Kind, uVar10);
                                cond = (uVar2 > 0x783u);
                            }

                            if (cond) {
                                int32_t r = (int32_t)CALL(Card_IsFusion, uVar10);
                                if (r == 0) {
                                    uint32_t val = GAME_VAR(uint32_t, addr);
                                    uint32_t idx = (val >> 12) & 1u;
                                    uint16_t cnt = FIELD(uint16_t, param_1, (idx + 3u) * 2u);
                                    FIELD(uint16_t, param_1, (idx + 3u) * 2u) =
                                        (uint16_t)(cnt + 1u);
                                }
                            }
                        }
                    }

                    off += 0x90;
                    bit += 1;
                } while (off < 0x2d0);
            }

            return 0x7fu;
        }
        break;
    }
    }

    return 0;
}
