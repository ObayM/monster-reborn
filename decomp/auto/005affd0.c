#include "../types/duel.h"

/* the best stat of the owner's monsters, guessed for the ones the viewer can't see */
GAME_FN(0x5affd0, CDECLCALL, int32_t, Cpu_GetBestStat, (uint32_t viewer, uint32_t owner, int32_t skipPlace, int32_t useAttack, int32_t useDefense)) {
    int32_t stats[3];
    int32_t best = -1;

    for (int32_t place = 0; place < 5; place++) {
        if (place == skipPlace || !PLACE_OF(owner, place)->card.id) continue;
        if (viewer == owner) {
            CALL(Monster_CalcStatsTurnedUp, owner, place, stats);
        } else {
            CALL(Cpu_GuessStats, owner, place, stats);
        }
        int32_t stat = 0;
        if (useAttack && stats[1] >= 0) stat = stats[1];
        if (useDefense && stat <= stats[2]) stat = stats[2];
        if (stat > best) best = stat;
    }
    return best;
}
