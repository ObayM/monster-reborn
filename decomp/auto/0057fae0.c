#include "../types/duel.h"

GAME_FN(0x57fae0, CDECLCALL, uint32_t, CanUse_KunaiWithChain,
        (Effect *effect, uint32_t cause, uint32_t part)) {
    if (part != 0)
        return 0;
    if (effect->index != 0x12)
        return 1;

    uint32_t player = effect->value & 0xff;
    uint32_t place = effect->value >> 8 & 0xff;
    Place *target = PLACE_OF(player, place);

    if (target->card.id == 0)
        return 1;
    if (target->defense)
        return 1;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 1;
    return effect->player != player ? 2 : 1;
}
