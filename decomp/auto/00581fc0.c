#include "../types/duel.h"

GAME_FN(0x581fc0, CDECLCALL, uint32_t, CanUse_DarkMagicCurtain, (Effect *effect)) {
    uint32_t player = effect->player;

    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;
    if ((PLAYER_OF(player)->places[PLACE_ITSELF].state & 1 << PLAYER_FLAG_SUMMONED) != 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}
