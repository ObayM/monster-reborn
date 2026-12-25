#include "../types/duel.h"

GAME_FN(0x570b40, CDECLCALL, uint32_t, Player_CanSpecialSummon, (uint32_t player)) {
    if (CALL(Field_CountActive, player, KIND_JAM_BREEDING_MACHINE) != 0) {
        return 0;
    }
    return CALL(Player_CanSpecialSummonTokens, player);
}
