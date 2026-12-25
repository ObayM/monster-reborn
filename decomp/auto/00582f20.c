#include "../types/duel.h"

/* The Summoner tributes itself, so its own place doesn't count toward the tribute */
GAME_FN(0x582f20, CDECLCALL, uint32_t, CanUse_SummonerOfIllusions, (Effect *effect, uint32_t unused, uint32_t part)) {
    (void)unused;
    if (part != 0) {
        return 0;
    }

    if (CALL(Selection_Build, effect->player, KIND_SUMMONER_OF_ILLUSIONS, 0) == 0) {
        return 0;
    }

    if (CALL(Field_CountTributes, effect->player, TABLE_SPOT(effect->player, effect->place)) == 0) {
        return 0;
    }

    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}
