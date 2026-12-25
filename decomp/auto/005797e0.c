#include "../types/events.h"

/* shuffles the hand; the random seed goes into the event */
GAME_FN(0x5797e0, CDECLCALL, uint32_t, Hand_PostShuffle, (uint32_t player)) {
    uint32_t seed = CALL(Rand_Next);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_HAND), seed, seed >> 16, 0);
}
