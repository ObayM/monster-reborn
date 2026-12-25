#include "../types/duel.h"

/* Deal of Phantom: marks the target monster with how many monsters are in its owner's graveyard */
GAME_FN(0x591210, CDECLCALL, uint16_t, Run_DealOfPhantom, (Effect *effect)) {
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    Place *place = PLACE_OF(target & 1, (target >> 8) & 0xff);
    if (!place->face_up) return 0;
    if (place->card.id == 0) return 0;

    uint32_t dead = CALL(Grave_CountMonsters, effect->player);
    uint32_t from = (dead & 0xffff0000) | effect->id;
    uint32_t link = ((dead & 0xff) << 8) | LINK_STATS_MARK;

    CALL(Event_AddLink, effect->player, from, target, link);
    return 0;
}
