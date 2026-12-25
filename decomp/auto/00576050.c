#include "../types/events.h"

/* posts the event that moves the first deck card of the given kind to the hand */
GAME_FN(0x576050, CDECLCALL, uint32_t, CardBank_FindAndPost, (uint32_t player, uint32_t kind)) {
    uint32_t owner = player & 1;
    uint8_t *bankbase = &Player_HandCount + owner * 0xd44u;
    uint16_t counts = *(uint16_t *)bankbase;    /* hand_count, then deck_count */
    if ((counts & 0xff00u) == 0)
        return 0;
    uint32_t deck_count = (uint32_t)(counts >> 8);
    uint32_t *entries = (uint32_t *)(bankbase + 0x80c); /* the deck */
    for (uint32_t i = 0; i < deck_count; i++) {
        uint32_t entry = entries[i];
        uint16_t id = (uint16_t)CALL(Card_Kind, entry & 0xfff);
        if (id == (uint16_t)kind) {
            uint32_t arg3 = ((uint32_t)(counts & 0xff) << 8) | (owner | PLACE_HAND << 1);
            uint32_t arg2 = (Card_Serial(entry) << 8) | (owner | PLACE_DECK << 1);
            CALL(Event_Post, EVENT_MOVE_CARD, arg2, arg3, 0);
            return 1;
        }
    }
    return 0;
}
