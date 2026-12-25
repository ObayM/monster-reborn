#include "../types/duel.h"

/* Only the card's lasting effect can bring out the next level from the deck */
GAME_FN(0x57fb70, CDECLCALL, uint32_t, CanUse_LevelUp, (Effect *effect)) {
    if (effect->part != 1)
        return 1;

    uint32_t player = effect->by_other ^ effect->player;
    uint32_t spot = CALL(Place_AttachedTo, effect->player, effect->place);
    if ((uint16_t)spot == 0xffff)
        return 0;

    uint32_t host = spot & 0xff;
    uint32_t host_place = spot >> 8 & 0xff;

    if (CALL(Place_CanTribute, player, host, host_place) == 0)
        return 0;

    if (CALL(Field_CountFreeZones, player) == 0) {
        if (host != player)
            return 0;
        if (CALL(Zone_IsUsable, host, host_place) == 0)
            return 0;
    }

    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;

    return CALL(Deck_CountKind, player, 0x170) != 0 ? 2 : 0;
}
