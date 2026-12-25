#include "../types/events.h"

/* Sends a card from the graveyard to the hand, or back to the fusion pile if it is fusion material. */

GAME_FN(0x575c40, CDECLCALL, uint32_t, Grave_ToHand, (uint32_t player, uint32_t *card)) {
    volatile uint16_t *card_low = (volatile uint16_t *)card;
    volatile uint8_t *hand_count = (volatile uint8_t *)(ADDR(Player_HandCount) + (player & 1u) * 0xd44u);

    if ((int32_t)CALL(Grave_FindCard, player, (uint32_t)card) < 0)
        return 0;

    uint32_t id = (uint32_t)(*card_low) & 0xfffu;
    uint32_t count = (uint32_t)(*hand_count);
    uint32_t is_fusion = CALL(Card_IsFusion, id);
    uint32_t word = *(volatile uint32_t *)card;

    uint32_t to_spot = (PLACE_HAND + (is_fusion != 0 ? 1u : 0u)) | (count << 7);
    uint32_t to = (to_spot << 1) | (player & 1u);

    uint32_t serial = (((word >> 24) & 0x7fu) << 1);
    serial = (serial + ((word >> 12) & 1u)) & 0xffu;
    uint32_t grave_spot = (player & 1u) | (PLACE_GRAVE << 1);
    uint32_t from = (serial << 8) | grave_spot;

    CALL(Event_Post, EVENT_MOVE_CARD, from, to, 0u);

    id = (uint32_t)(*card_low) & 0xfffu;
    if (CALL(Card_IsFusion, id) != 0)
        return 1;

    count = (uint32_t)(*hand_count);
    id = (uint32_t)(*card_low) & 0xfffu;
    uint32_t kind = CALL(Card_Kind, id);

    uint32_t number = ((player != 0) ? 0x8000u : 0u) | EVENT_SHOW_HAND_CARD;
    CALL(Event_Post, number, kind, count, 0u);
    return 1;
}
