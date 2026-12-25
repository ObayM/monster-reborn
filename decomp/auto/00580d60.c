#include "../types/duel.h"

GAME_FN(0x580d60, CDECLCALL, uint32_t, CanUse_SoulRelease, (Effect *effect)) {
    uint32_t player = effect->player;
    if (CALL(Player_CanBanishGrave, player) == 0)
        return 0;

    player = effect->player;
    if (CALL(Player_HasMark, player, KIND_SPIRIT_ELIMINATION) != 0) {
        player = effect->player;
        return (int32_t)CALL(Field_CountMonsters, player) > 0;
    }

    if ((Player_GraveCount & 0xff) != 0)
        return 1;
    return (Player1_GraveCount & 0xff) != 0;
}
