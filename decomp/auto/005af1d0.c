#include "../types/duel.h"

/* the hand monster with the strongest attack to summon, level 5 or more if there is one */
GAME_FN(0x5af1d0, CDECLCALL, uint32_t, Cpu_PickStrongestInHand, (Player *players, uint32_t player)) {
    uint32_t best_score = 0xffffffffu;
    uint32_t best_index = 0xffffffffu;
    Player *p = &players[player & 1];

    if (PLAYER_OF(player)->hand_count != 0) {
        for (uint32_t i = 0; (int32_t)i < (int32_t)PLAYER_OF(player)->hand_count; i++) {
            uint32_t card = p->hand[i].id;
            if (card == 0 || (uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
                continue;
            if (CALL(Card_IsSpecialSummonOnly, card) != 0)
                continue;
            uint32_t kind = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, player, 1, kind) != 0)
                continue;
            uint32_t attack = (uint32_t)(uint16_t)CALL(Card_Attack, card);
            if ((int32_t)attack <= (int32_t)best_score)
                continue;
            if ((uint16_t)CALL(Card_Level, card) > 4u) {
                best_score = attack;
                best_index = i;
            }
        }
        if ((int32_t)best_index >= 0)
            return best_index;
    }

    if (PLAYER_OF(player)->hand_count != 0) {
        for (uint32_t i = 0; (int32_t)i < (int32_t)PLAYER_OF(player)->hand_count; i++) {
            uint32_t card = p->hand[i].id;
            if (card == 0 || (uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
                continue;
            if (CALL(Card_IsSpecialSummonOnly, card) != 0)
                continue;
            uint32_t kind = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, player, 1, kind) != 0)
                continue;
            uint32_t attack = (uint32_t)(uint16_t)CALL(Card_Attack, card);
            if ((int32_t)attack <= (int32_t)best_score)
                continue;
            best_score = attack;
            best_index = i;
        }
    }
    return best_index;
}
