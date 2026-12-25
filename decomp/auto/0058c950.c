#include "../types/duel.h"

/* Gives one monster half of the other's attack */
GAME_FN(0x58c950, CDECLCALL, uint16_t, Run_Riryoku, (Effect *effect))
{
    if (effect->negated) return 0;
    uint32_t source;
    if (!CALL(Effect_TargetIsThere, effect, 0, &source)) return 0;
    uint32_t target;
    if (!CALL(Effect_TargetIsThere, effect, 1, &target)) return 0;

    uint32_t source_player = source & 0xff;
    uint32_t source_place = source >> 8 & 0xff;
    uint32_t target_player = target & 0xff;
    uint32_t target_place = target >> 8 & 0xff;

    int32_t half = (int32_t)CALL(Half_RoundUp, CALL(Monster_Attack, source_player, source_place)) / 5;
    if (!PLACE_OF(source_player, source_place)->face_up) return 0;
    if (!PLACE_OF(target_player, target_place)->face_up) return 0;

    uint32_t value = (uint32_t)half | 0x4000u;
    uint32_t player = effect->player;
    CALL(Place_AddLinkFrom, player, value, source, LINK_STATS_MARK);
    CALL(Place_AddLinkFrom, effect->player, value, target, LINK_STATS_MARK | 0x100);
    return 0;
}
