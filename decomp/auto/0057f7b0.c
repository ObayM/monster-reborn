#include "../types/duel.h"

/* needs 1000 life points and someone to pick from a list */
GAME_FN(0x57f7b0, CDECLCALL, uint32_t, CanUse_MonsterEye, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(player)->life < 1000) {
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, player, kind, 0) > 0;
}
