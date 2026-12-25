#include "../types/duel.h"

/* Whether the player has any monster that can attack now. */
GAME_FN(0x5a0dd0, CDECLCALL, uint32_t, Player_CanBattle, (uint32_t player)) {
    if (Duel_Turn == 0) {
        return 0;
    }
    if ((PLAYER_OF(player)->places[PLACE_ITSELF].state & (1u << PLAYER_FLAG_NO_BATTLE)) != 0) {
        return 0;
    }
    CALL(Player_UpdateAttackers, ADDR(Player_LifePoints), player, 0, 1);
    return PLAYER_OF(player)->can_attack != 0;
}
