#include "../types/events.h"

GAME_FN(0x575fe0, CDECLCALL, uint32_t, Grave_Banish, (uint32_t player, uint32_t *card, uint32_t how)) {
    CALL(Card_FindLocation, Card_Serial(*card));

    uint32_t owner = player & 1;
    uint32_t to = (how & 0xffff0000u) | owner | 0x11eu;
    uint32_t from = Card_Serial(*card) << 8 | owner | 0x1cu;

    return CALL(Event_Post, EVENT_MOVE_CARD, from, to, how != 0);
}
