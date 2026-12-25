#include "../types/duel.h"

GAME_FN(0x575970, CDECLCALL, uint32_t, Hand_Discard, (uint32_t player, int32_t index, uint32_t to_grave))
{
    uint32_t card = CALL(Card_At, player, PLACE_HAND, index, to_grave);
    return CALL(Hand_Remove, player, index, card, to_grave);
}
