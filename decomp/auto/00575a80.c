#include "../types/events.h"

/* the card goes from the hand to its owner's banished cards */
GAME_FN(0x575a80, CDECLCALL, uint32_t, Card_Banish, (uint32_t player, uint32_t *card, uint32_t how))
{
    uint32_t word = *card;
    uint32_t owner = word >> 12 & 1;
    uint32_t to = (uint32_t)PLAYER_OF(owner)->banished_count << 8 | owner | PLACE_BANISHED << 1;
    uint32_t from = (player & 1) | PLACE_HAND << 1 | Card_Serial(word) << 8;
    return CALL(Event_Post, EVENT_MOVE_CARD, from, to, how);
}
