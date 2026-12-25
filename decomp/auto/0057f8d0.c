#include "../types/duel.h"

/* Cyber Stein: costs 5000 life points, needs a card in the fusion pile and a free monster zone */
GAME_FN(0x57f8d0, CDECLCALL, int32_t, CanUse_CyberStein, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(player)->life <= 5000) {
        return 0;
    }
    if (PLAYER_OF(player)->fusion_count == 0) {
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    return CALL(Field_CountFreeZones, effect->player) != 0;
}
