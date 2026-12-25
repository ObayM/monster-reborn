#include "../types/duel.h"

/* Dark Jeroid: counts a mark down on the race 7 monster it targets */
GAME_FN(0x58e950, CDECLCALL, uint16_t, Run_DarkJeroid, (Effect *effect))
{
    uint32_t spot;
    if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, &spot)) return 0;
    uint32_t player = spot & 0xff, place = spot >> 8 & 0xff;
    Place *there = PLACE_OF(player, place);
    if (player == effect->player || !there->card.id || !there->face_up) return 0;
    if ((uint16_t)CALL(Monster_Race, player, place) != 7) return 0;
    uint32_t turns = effect->player == DUEL.phase.player ? 2 : 1;
    CALL(Event_AddLink, player, effect->id, TABLE_SPOT(player, place), effect->player << 8 | turns << 4 | LINK_MARK);
    return 0;
}
