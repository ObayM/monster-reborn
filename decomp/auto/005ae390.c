#include "../types/duel.h"

/* every Chain Energy on the table costs 500 life points per turn */
GAME_FN(0x5ae390, CDECLCALL, uint32_t, Cpu_CanAffordChainEnergy, (uint32_t side)) {
    int32_t cost = (int32_t)CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY) * 500;
    return PLAYER_OF(side)->life > cost;
}
