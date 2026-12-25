#include "../types/events.h"

GAME_FN(0x5783c0, CDECLCALL, uint32_t, Event_ShowEffectAt,
        (uint32_t player, uint32_t spot_player, uint32_t card, uint32_t place)) {
    uint32_t spot = (uint8_t)place << 8 | (uint8_t)spot_player;
    uint32_t kind = CALL(Card_Kind, card, spot, 0);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_EFFECT), kind, spot, 0);
}
