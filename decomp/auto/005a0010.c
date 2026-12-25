#include "../types/duel.h"

GAME_FN(0x5a0010, CDECLCALL, uint32_t, Menu_CanViewPile, (uint32_t player, uint32_t place)) {
    uint32_t pile = place - PLACE_FUSION;
    if (pile > 3) {
        return pile & 0xffff0000u;
    }
    if (place == PLACE_GRAVE || place == PLACE_BANISHED) {
        return 0x1000;
    }
    if (place == PLACE_DECK) {
        if (CALL(Duel_CanViewAll) == 0) {
            return 0;
        }
    }
    uint32_t other = !SEATS.viewer;
    uint32_t r = player;
    if (player == other) {
        r = CALL(Duel_CanViewAll);
        if (r == 0) {
            return 0;
        }
    }
    return (r & 0xffff0000u) | 0x1000;
}
