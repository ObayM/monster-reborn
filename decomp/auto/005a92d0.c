#include "../types/events.h"

/* Asks the player to discard a random card of their hand, one card per call */
GAME_FN(0x5a92d0, CDECLCALL, uint32_t, Ask_DiscardRandom, (uint32_t player, uint32_t to_grave, uint32_t count)) {
    uint32_t side = player & 1;
    uint16_t counts = FIELD(uint16_t, (void *)ADDR(Player_HandCount), side * 0xd44);

    if ((uint8_t)counts == 0)
        return 1;

    uint16_t state = Question_State;

    if ((state & 0xfe00) == 0) {
        uint32_t left = Discard_Left;
        Discard_Left = left ^ ((left ^ count) & 0xff);
        uint32_t new_state = ((state & 0xfe00) + 0x200) ^ (state & 0x1ff);
        Question_State = (uint16_t)new_state;
        return 0;
    }

    if ((Discard_Left & 0xff) == 0)
        return 1;

    uint32_t pick = CALL(Rand_Range, (uint32_t)(counts & 0xff));

    CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_RANDOM_PICK), 0, 0, 0);
    CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player, ((pick & 0xff) << 8) | PLACE_HAND, 0);
    CALL(Hand_Discard, player, pick, to_grave);

    uint32_t left = Discard_Left;
    Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
    return 0;
}
