#include "../types/events.h"

/* sends the top cards of a deck to the banished pile */
GAME_FN(0x578b80, CDECLCALL, uint32_t, Deck_BanishTop, (uint32_t player, uint32_t count)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_DISCARD_DECK), count, 1, 0);
}
