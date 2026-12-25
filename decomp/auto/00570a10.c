#include "../types/duel.h"

/* Chain Energy: 500 life points for every card on the table */
GAME_FN(0x570a10, CDECLCALL, uint32_t, Player_CanPayChainEnergy, (uint32_t player, uint32_t id)) {
    if (CALL(Card_IsProhibited, id, 0xffffffff) != 0) {
        return 0;
    }
    int32_t limit = (int32_t)CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY) * 500;
    return PLAYER_OF(player)->life > limit;
}
