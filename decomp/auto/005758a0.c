#include "../types/events.h"

GAME_FN(0x5758a0, CDECLCALL, uint32_t, Hand_ToDeck, (uint32_t player, uint32_t index, uint32_t how))
{
    uint32_t word = *(uint32_t *)CALL(Card_At, player, PLACE_HAND, index);
    uint32_t owner = word >> 12 & 1;
    uint32_t from = (player & 1) | PLACE_HAND << 1 | Card_Serial(word) << 8;
    uint32_t to = owner | PLACE_DECK << 1 | (how == 0) << 8;
    return CALL(Event_Post, EVENT_MOVE_CARD, from, to, 0);
}
