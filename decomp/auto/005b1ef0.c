#include "../types/duel.h"

/* Graverobber's Retribution, counting the other player's banished monsters */
GAME_FN(0x5b1ef0, CDECLCALL, uint32_t, Cpu_WantsGraverobbersRetribution, (Effect *effect)) {
    return CALL(Banished_CountMonsters, effect->player ^ 1, 1u);
}
