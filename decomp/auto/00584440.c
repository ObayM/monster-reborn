#include "../types/events.h"

/* shuffles the deck, then brings a card from the graveyard into it, one step per call */
GAME_FN(0x584440, CDECLCALL, uint32_t, Run_GraveIntoDeck, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    switch (step) {
    case 0x7e:
        return CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 1, 0, 0) & 0xffff0000u;
    case 0x7f:
        return (CALL(Event_Post, EVENT_OF(effect->player, EVENT_GRAVE_INTO_DECK), 1, 0, 0) & 0xffff0000u) | 0x7e;
    case 0x80:
        return 0x7f;
    default:
        return (step - 0x80) & 0xffff0000u;
    }
}
