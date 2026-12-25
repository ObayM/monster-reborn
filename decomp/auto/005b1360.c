#include "../decomp.h"

/* the card in hand whose summon makes the battles go best */
GAME_FN(0x5b1360, CDECLCALL, int32_t, Cpu_PickSummonToAttack, (uint32_t param_1, int32_t param_2)) {
    uint32_t pl = param_1;
    int32_t best = -1;
    int32_t bestScore = (int32_t)CALL(Cpu_ForecastBattles, pl);
    uint32_t bestSub = (GAME_VAR(uint8_t, Cpu_BattleLosses) >> 3) & 7;
    uint32_t off = (pl & 1) * 0xd44;
    int32_t idx = 0;
    uint32_t buf[3];
    uint32_t *pp;

    if (GAME_VAR(uint8_t, Player_HandCount + off) == 0)
        return -1;
    pp = (uint32_t *)(Player_Hand + off);
    do {
        uint32_t card = *(uint16_t *)pp & 0xfff;
        if (CALL(Summon_CheckNormal, pl, card) != 0) {
            uint32_t id = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, pl, 2, id) == 0 && CALL(Cpu_LikesFaceDown, card) == 0) {
                uint32_t mode = 0;
                uint32_t t = CALL(Card_Level, card) & 0xffff;
                int go = 0;
                if (t >= 1 && t <= 4) {
                    if (param_2 != 1) go = 1;
                } else if (t == 5 || t == 6) {
                    if (param_2 != 0) {
                        uint16_t r = (uint16_t)CALL(Cpu_PickTributeFor, pl, 0xffffffff, card, 0);
                        FIELD(uint16_t, &param_1, 0) = r;
                        if (r != 0xffff) { mode = 1; go = 1; }
                    }
                } else {
                    if (param_2 != 0) {
                        uint16_t r = (uint16_t)CALL(Cpu_PickTributeFor, pl, 0xffffffff, card, 0);
                        uint16_t r2;
                        FIELD(uint16_t, &param_1, 0) = r;
                        r2 = (uint16_t)CALL(Cpu_PickTributeFor, pl, param_1 & 0xffff, card, 0);
                        FIELD(uint16_t, &param_1, 2) = r2;
                        if (r2 != 0xffff) { mode = 2; go = 1; }
                    }
                }
                if (go) {
                    uint32_t ret;
                    int32_t score;
                    uint32_t v;
                    int upd = 0;
                    CALL(Cpu_SaveField, pl);
                    CALL(Cpu_TurnToAttack, pl);
                    ret = CALL(Cpu_TrySummon, pl, card, mode, &param_1);
                    CALL(Monster_CalcStats, pl, ret, buf);
                    score = (int32_t)CALL(Cpu_PlayOutBattles, pl);
                    v = CALL(Field_CountMonsters, pl);
                    GAME_VAR(uint16_t, Cpu_BattleLosses) = (uint16_t)(((v & 7) << 6) | (GAME_VAR(uint16_t, Cpu_BattleLosses) & 0xfe3f));
                    v = CALL(Field_CountMonsters, 1 - pl);
                    GAME_VAR(uint16_t, Cpu_BattleLosses) = (uint16_t)(((v & 7) << 9) | (GAME_VAR(uint16_t, Cpu_BattleLosses) & 0xf1ff));
                    CALL(Cpu_RestoreField, pl);
                    if ((int32_t)buf[1] >= 900 &&
                        ((uint32_t)GAME_VAR(uint16_t, 0xa579ac) & (1u << (ret & 31))) != 0) {
                        if (score > bestScore) upd = 1;
                        else if (score == bestScore &&
                                 (int32_t)bestSub < (int32_t)((GAME_VAR(uint8_t, Cpu_BattleLosses) >> 3) & 7) &&
                                 (GAME_VAR(uint32_t, Cpu_BattleLosses) & 0x1c0) != 0) upd = 1;
                        if (upd) {
                            bestScore = score;
                            best = idx;
                            bestSub = (GAME_VAR(uint8_t, Cpu_BattleLosses) >> 3) & 7;
                        }
                    }
                }
            }
        }
        idx++;
        pp++;
    } while (idx < (int32_t)GAME_VAR(uint8_t, Player_HandCount + off));
    return best;
}
