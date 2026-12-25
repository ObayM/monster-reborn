#include "../types/events.h"

/* a card used as fusion material goes back to the fusion pile, otherwise to the deck */
GAME_FN(0x575900, CDECLCALL, void, Grave_ToDeck, (uint32_t player, uint32_t serial, uint32_t how))
{
    if ((int32_t)CALL(Grave_FindCopy, player, serial) < 0)
        return;
    uint32_t card = CALL(Card_IdFromSerial, serial);
    uint32_t place = CALL(Card_IsFusion, card) ? PLACE_FUSION : PLACE_DECK;
    uint32_t how_bits = ((how & 0xffff0000) | (how == 0)) << 7;
    uint32_t from = (player & 1) | PLACE_GRAVE << 1 | (serial & 0xff) << 8;
    uint32_t to = ((how_bits | place) << 1) | (player & 1);
    CALL(Event_Post, EVENT_MOVE_CARD, from, to, 0);
}
