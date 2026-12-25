#include "../types/duel.h"

/* the hand is open to the other player (Player_State bit 3) */
GAME_FN(0x56d3c0, CDECLCALL, uint32_t, Player_HandIsOpen, (uint32_t player))
{
    return PLACE_OF(player, PLACE_ITSELF)->state >> PLAYER_FLAG_HAND_OPEN & 1;
}
