#include "../types/duel.h"

/* Copycat: marks itself with the lasting effect of the face-up card it points at */
GAME_FN(0x58e790, CDECLCALL, uint16_t, Run_Copycat, (Effect *effect))
{
    uint32_t target;
    if (!CALL(Effect_TargetIsThere, effect, 0, &target)) return 0;
    uint32_t player = target & 0xff, place = target >> 8 & 0xff;
    Place *there = PLACE_OF(player, place);
    if (!there->card.id || !there->face_up) return 0;
    CALL(Event_AddLink, effect->player, there->card.id | 0x6000, TABLE_SPOT(effect->player, effect->place), LINK_LASTING_MARK);
    return 0;
}
