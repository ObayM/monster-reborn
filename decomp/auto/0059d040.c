#include "../types/events.h"

/* Pays 500 life for each active Chain Energy */
GAME_FN(0x59d040, CDECLCALL, void, Player_PayChainEnergy, (uint32_t player)) {
    int32_t count = CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY);
    if (count > 0) {
        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_WORKING), KIND_CHAIN_ENERGY, 1, 0);
        CALL(Player_PayLife, player, (uint32_t)(count * 500));
    }
}
