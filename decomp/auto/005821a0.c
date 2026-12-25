#include "../types/duel.h"

GAME_FN(0x5821a0, CDECLCALL, uint32_t, CanUse_Scapegoat, (Effect *effect)) {
    uint32_t player = effect->player;
    if (PLAYER_OF(player)->places[PLACE_ITSELF].state & (1u << PLAYER_FLAG_SUMMONED)) return 0;
    if ((int32_t)CALL(Field_CountFreeZones, player) < 4) return 0;
    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}
