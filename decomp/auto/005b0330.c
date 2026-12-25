#include "../decomp.h"

typedef struct SlotInfo SlotInfo;
struct SlotInfo {
    uint32_t f0;      /* 0x00 */
    int32_t attack;   /* 0x04 */
    int32_t defense;  /* 0x08 */
};
_Static_assert(sizeof(SlotInfo) == 12, "SlotInfo");

/* the attack the player's monsters are believed to have together */
GAME_FN(0x5b0330, CDECLCALL, int32_t, Cpu_SumAttack, (uint32_t viewer, uint32_t player)) {
    int32_t sum = 0;
    for (uint32_t i = 0; i < 5; i++) {
        SlotInfo stats;
        if (viewer == player)
            CALL(Monster_CalcStatsTurnedUp, player, i, &stats);
        else
            CALL(Cpu_GuessStats, player, i, &stats);
        sum += stats.attack;
    }
    return sum;
}
