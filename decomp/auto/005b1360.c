#include "../types/duel.h"

/* the card in hand whose summon makes the battles go best */
/* The card in hand whose summon makes the battles go best, -1 if none. The tributes for it are kept
 * in the slot the player came in. */
GAME_FN(0x5b1360, CDECLCALL, int32_t, Cpu_PickSummonToAttack, (uint32_t slot, int32_t tribute_mode)) {
    uint32_t player = slot;
    int32_t best = -1;
    int32_t best_score = (int32_t)CALL(Cpu_ForecastBattles, player);
    uint32_t best_losses = (GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses)) >> 3) & 7;
    int32_t index = 0;
    uint32_t stats[3];
    const Card *hand = PLAYERS[player & 1].hand;

    if (PLAYERS[player & 1].hand_count == 0)
        return -1;
    do {
        uint32_t card = hand[index].id;
        if (CALL(Summon_CheckNormal, player, card) != 0) {
            uint32_t id = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, player, 2, id) == 0 && CALL(Cpu_LikesFaceDown, card) == 0) {
                uint32_t tributes = 0;
                uint32_t level = CALL(Card_Level, card) & 0xffff;
                int try_summon = 0;
                if (level >= 1 && level <= 4) {
                    if (tribute_mode != 1) try_summon = 1;
                } else if (level == 5 || level == 6) {
                    if (tribute_mode != 0) {
                        uint16_t r = (uint16_t)CALL(Cpu_PickTributeFor, player, 0xffffffff, card, 0);
                        FIELD(uint16_t, &slot, 0) = r;
                        if (r != 0xffff) { tributes = 1; try_summon = 1; }
                    }
                } else {
                    if (tribute_mode != 0) {
                        uint16_t r = (uint16_t)CALL(Cpu_PickTributeFor, player, 0xffffffff, card, 0);
                        uint16_t r2;
                        FIELD(uint16_t, &slot, 0) = r;
                        r2 = (uint16_t)CALL(Cpu_PickTributeFor, player, slot & 0xffff, card, 0);
                        FIELD(uint16_t, &slot, 2) = r2;
                        if (r2 != 0xffff) { tributes = 2; try_summon = 1; }
                    }
                }
                if (try_summon) {
                    uint32_t ret;
                    int32_t score;
                    uint32_t v;
                    CALL(Cpu_SaveField, player);
                    CALL(Cpu_TurnToAttack, player);
                    ret = CALL(Cpu_TrySummon, player, card, tributes, &slot);
                    CALL(Monster_CalcStats, player, ret, stats);
                    score = (int32_t)CALL(Cpu_PlayOutBattles, player);
                    v = CALL(Field_CountMonsters, player);
                    Cpu_BattleLosses = (uint16_t)(((v & 7) << 6) | (Cpu_BattleLosses & 0xfe3f));
                    v = CALL(Field_CountMonsters, 1 - player);
                    Cpu_BattleLosses = (uint16_t)(((v & 7) << 9) | (Cpu_BattleLosses & 0xf1ff));
                    CALL(Cpu_RestoreField, player);
                    if ((int32_t)stats[1] >= 900 &&
                        ((uint32_t)Cpu_WillAttack & (1u << (ret & 31))) != 0) {
                        if (score > best_score
                            || (score == best_score &&
                                 (int32_t)best_losses < (int32_t)((GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses)) >> 3) & 7) &&
                                 (GAME_VAR(uint32_t, ADDR(Cpu_BattleLosses)) & 0x1c0) != 0)) {
                            best_score = score;
                            best = index;
                            best_losses = (GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses)) >> 3) & 7;
                        }
                    }
                }
            }
        }
        index++;
    } while (index < (int32_t)PLAYERS[player & 1].hand_count);
    return best;
}
