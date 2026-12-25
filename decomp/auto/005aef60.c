#include "../types/duel.h"

/* attack plus defense: the smaller, the weaker the card */
static int32_t Hand_CardCost(uint32_t id)
{
    uint32_t defense = (uint16_t)CALL(Card_Defense, id);
    uint32_t attack = CALL(Card_Attack, id) & 0xffff;
    return (int32_t)(defense + attack);
}

/* Finds the weakest monster in a hand to give away, passing over cards the computer would rather
 * keep. The real hand is searched first, then the one in `players`, each round with weaker
 * conditions. Returns its place in the hand, -1 when nothing fits. */
GAME_FN(0x5aef60, CDECLCALL, uint32_t, Cpu_PickWeakestInHand, (Player *players, uint32_t player)) {
    Player *copy = &players[player & 1];
    int32_t best = -1;
    int32_t best_cost = 9999;

    /* the real hand, plain monsters only */
    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        uint32_t id = PLAYER_OF(player)->hand[i].id;
        if (id != 0 && (uint16_t)CALL(Card_Type, id) < TYPE_TRAP && (uint16_t)CALL(Card_Frame, id) == 0) {
            uint32_t kind = CALL(Card_Kind, id);
            if (CALL(Cpu_ShouldKeep, player, 1, kind, id) == 0) {
                int32_t cost = Hand_CardCost(id);
                if (cost < best_cost) {
                    best_cost = cost;
                    best = i;
                }
            }
        }
    }
    if (best >= 0)
        return best;

    /* the hand in `players`, monsters of any kind */
    best_cost = 9999;
    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        uint32_t id = copy->hand[i].id;
        if (id != 0 && (uint16_t)CALL(Card_Type, id) < TYPE_TRAP) {
            uint32_t kind = CALL(Card_Kind, id);
            if (CALL(Cpu_ShouldKeep, player, 1, kind, id) == 0) {
                int32_t cost = Hand_CardCost(id);
                if (cost < best_cost) {
                    best_cost = cost;
                    best = i;
                }
            }
        }
    }
    if (best >= 0)
        return best;

    /* still nothing: any card at all */
    best_cost = 9999;
    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        uint32_t id = copy->hand[i].id;
        uint32_t kind = CALL(Card_Kind, id);
        if (CALL(Cpu_ShouldKeep, player, 1, kind, id) == 0) {
            int32_t cost = Hand_CardCost(id);
            if (cost < best_cost) {
                best_cost = cost;
                best = i;
            }
        }
    }
    return best;
}
