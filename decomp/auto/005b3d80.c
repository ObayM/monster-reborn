#include "../types/duel.h"

typedef struct {
    int32_t f0; /* 0x00 */
    int32_t f1; /* 0x04 */
    int32_t f2; /* 0x08 */
} EvalOut_5b3d80;
_Static_assert(offsetof(EvalOut_5b3d80, f0) == 0, "f0");
_Static_assert(offsetof(EvalOut_5b3d80, f1) == 4, "f1");
_Static_assert(offsetof(EvalOut_5b3d80, f2) == 8, "f2");

/* the player's monster with the highest or lowest attack or defense, by the signs */
GAME_FN(0x5b3d80, CDECLCALL, int32_t, Cpu_PickTarget,
        (uint16_t *card, uint32_t player, int32_t attack, int32_t defense, int32_t skipPlace)) {
    int32_t effectIndex = (int32_t)CALL(Effect_Find, *card);
    int32_t bestValue = -1;
    int32_t bestPlace = -1;
    uint32_t bankWords = (player & 1u) * 849u; /* 0xd44 / 4 */
    uint32_t *cardWords = &Place_Card;
    uint32_t *targetFns = &Effect_TargetFn;

    for (int32_t offset = 0, place = 0; offset < 0x2d0; offset += 0x90, place++) {
        if (place == skipPlace) continue;

        uint32_t cardWord = cardWords[bankWords + (uint32_t)offset / 4u];
        if ((cardWord & 0xfff) == 0) continue;

        if (effectIndex >= 0) {
            uint32_t check = targetFns[(uint32_t)effectIndex * 6u];
            if (check != 0) {
                uint32_t spot = TABLE_SPOT(player & 0xff, place & 0xff);
                if (CALL_CDECL(check, card, spot) == 0) continue;
            }
        }

        EvalOut_5b3d80 stats;
        CALL(Monster_CalcStats, player, place, &stats);

        int32_t value;
        if (attack != 0) {
            value = stats.f1;
            if (defense != 0) value = (stats.f2 < stats.f1) ? stats.f1 : stats.f2;
        } else {
            value = (defense != 0) ? stats.f2 : 0;
        }

        if (bestValue < 0) {
            bestValue = value;
            bestPlace = place;
        } else {
            int better = 0;
            if (attack > 0 && value > bestValue) better = 1;
            if (attack < 0 && value < bestValue) better = 1;
            if (defense > 0 && value > bestValue) better = 1;
            if (defense < 0 && value < bestValue) better = 1;
            if (better) {
                bestValue = value;
                bestPlace = place;
            }
        }
    }
    return bestPlace;
}
