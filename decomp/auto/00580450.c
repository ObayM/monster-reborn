#include "../types/duel.h"

/* The trap must lie in a spell zone and point at a face up monster with 2000 attack or less */
GAME_FN(0x580450, CDECLCALL, uint32_t, CanUse_ChainDestruction, (Effect *effect)) {
    if (effect->index < 5 || effect->index > 7)
        return 0;

    uint32_t spot = effect->value;
    uint32_t player = spot >> 8 & 1;
    uint32_t place = spot >> 9 & 0xf;
    const Place *target = PLACE_OF(player, place);

    if (target->card.id == 0)
        return 0;
    if (!target->face_up)
        return 0;
    if (!CALL(Place_CanBeTargeted, player, place))
        return 0;
    return (int32_t)CALL(Monster_Attack, player, place) <= 2000 ? 2 : 0;
}
