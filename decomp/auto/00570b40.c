#include "../decomp.h"

GAME_FN(0x570b40, CDECLCALL, uint32_t, Player_CanSpecialSummon, (uint32_t a)) {
    if (CALL(Field_CountActive, a, 0x592) != 0) {
        return 0;
    }
    return CALL(Player_CanSpecialSummonTokens, a);
}
