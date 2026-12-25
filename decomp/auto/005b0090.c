#include "../types/duel.h"

/* out-parameter struct filled by Monster_CalcStatsTurnedUp / Cpu_GuessStats */
typedef struct SlotInfo SlotInfo;
struct SlotInfo {
    uint32_t f0;      /* 0x00 */
    int32_t attack;   /* 0x04 */
    int32_t defense;  /* 0x08 */
};
_Static_assert(sizeof(SlotInfo) == 12, "SlotInfo");

/* the monster with the best stats, skipping one place; the real stats are only
 * known when the asking player is the owner, otherwise they are guessed */
GAME_FN(0x5b0090, CDECLCALL, int32_t, Cpu_PickBestMonster, (uint32_t viewer, uint32_t player, int32_t skip_place, int32_t want_attack, int32_t want_defense)) {
    int32_t best_place = -1;
    int32_t best_score = -1;
    for (int32_t i = 0; i < 5; i++) {
        SlotInfo stats;
        int32_t score;
        if (i == skip_place) continue;
        if (PLACE_OF(player, i)->card.id == 0) continue;
        if (viewer == player)
            CALL(Monster_CalcStatsTurnedUp, player, i, &stats);
        else
            CALL(Cpu_GuessStats, player, i, &stats);
        score = 0;
        if (want_attack != 0 && stats.attack >= 0) score = stats.attack;
        if (want_defense != 0 && score <= stats.defense) score = stats.defense;
        if (score > best_score) {
            best_score = score;
            best_place = i;
        }
    }
    return best_place;
}
