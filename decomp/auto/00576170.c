#include "../types/events.h"

/* Marks the monster places that hold a face down monster; if there are more than one, they get shuffled */
GAME_FN(0x576170, CDECLCALL, void, Field_ShuffleSetMonsters, (uint32_t player, uint32_t mask)) {
    uint32_t random = CALL(Rand_Next); /* _rand */
    int count = 0;
    uint8_t *flags = (uint8_t *)(ADDR(Place_Flags) + 0xd44u * (player & 1u));

    for (int place = 0; place < 5; place++) {
        uint32_t card = *(uint32_t *)(flags - 6);
        uint16_t state = *(uint16_t *)flags;
        /* empty, face up, or in attack position: takes no part in the shuffle */
        if ((card & 0xfff) == 0 || (state & 2) != 0 || (state & 1) == 0) {
            mask &= ~(1u << place);
        } else {
            count++;
        }
        flags += 0x90;
    }

    if (count > 1) {
        uint32_t id = EVENT_OF(player, EVENT_SHUFFLE_SET_MONSTERS);
        CALL(Event_Post, id, random, random >> 16, mask);
    }
}
