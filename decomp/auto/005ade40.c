#include "../types/duel.h"

/* how strong the best monster it may attack with is, by its guess */
GAME_FN(0x5ade40, CDECLCALL, int32_t, Cpu_GetBestAttack, (uint32_t side, int32_t skip)) {
    uint32_t stats[3];
    int32_t best = -1;
    for (int32_t place = 0; place < 5; place++) {
        if (place == skip) continue;
        Place *spot = PLACE_OF(side, place);
        if (spot->card.id == 0) continue;
        if (CALL(Monster_MayAttack, side, place, 1) == 0) continue;
        CALL(Cpu_GuessStats, side, place, stats);
        if ((int32_t)stats[1] > best) best = (int32_t)stats[1];
    }
    return best;
}
