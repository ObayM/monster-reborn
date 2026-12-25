#include "../types/duel.h"

/* The three Magnet Warriors in the graveyard are tributed for one summon */
GAME_FN(0x580100, CDECLCALL, int32_t, CanUse_Valkyrion, (Effect *effect, uint32_t cause, uint32_t part)) {
    uint32_t player;
    uint32_t side;

    (void)cause;

    if (part != 0)
        return 0;

    player = effect->player;
    side = player ^ effect->by_other;

    if (CALL(Place_CanTribute, side, player, effect->place) == 0)
        return 0;

    if ((int32_t)CALL(Field_CountFreeZones, side) < 2 + (side != effect->player))
        return 0;

    if (CALL(Player_CanSpecialSummon, side) == 0)
        return 0;
    if (CALL(Grave_CountKind, side, KIND_ALPHA_THE_MAGNET_WARRIOR) == 0)
        return 0;
    if (CALL(Grave_CountKind, side, KIND_BETA_THE_MAGNET_WARRIOR) == 0)
        return 0;
    return CALL(Grave_CountKind, side, KIND_GAMMA_THE_MAGNET_WARRIOR) != 0 ? 2 : 0;
}
