#include "../types/duel.h"

/* how many monsters from the graveyard this one takes to be summoned */
GAME_FN(0x59def0, CDECLCALL, uint32_t, Card_GraveSummonCost, (uint32_t card))
{
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;

    switch (kind) {
    case KIND_DARK_NECROFEAR:
        return 3;
    case KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
        return 2;
    case KIND_BLASTER_DRAGON_RULER_OF_INFERNOS:
    case KIND_TIDAL_DRAGON_RULER_OF_WATERFALLS:
    case KIND_REDOX_DRAGON_RULER_OF_BOULDERS:
    case KIND_TEMPEST_DRAGON_RULER_OF_STORMS:
        return 1;
    default:
        return 0;
    }
}
