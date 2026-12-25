#include "../types/events.h"

/* Swaps the cards lying at two places on the table, both of which must hold one */
GAME_FN(0x575800, CDECLCALL, uint32_t, Field_SwapPlaces,
        (uint32_t player, uint32_t spot1, uint32_t spot2))
{
    uint32_t place1 = (spot1 >> 8) & 0xff;
    uint32_t index1 = (spot1 & 1) * 0x351 + place1 * 0x24;
    if ((*(uint16_t *)(ADDR(Place_Card) + index1 * 4) & 0xfff) == 0)
        return place1 * 0x90;

    uint32_t place2 = (spot2 >> 8) & 0xff;
    uint32_t index2 = (spot2 & 1) * 0x351 + place2 * 0x24;
    if ((*(uint16_t *)(ADDR(Place_Card) + index2 * 4) & 0xfff) == 0)
        return place2 * 0x90;

    CALL(Event_Post, EVENT_OF(player, EVENT_SWAP_PLACES), spot1, spot2, 0);
    CALL(Monster_ControlChanged, spot1, spot2);
    return CALL(Monster_ControlChanged, spot2, spot1);
}
