#include "../decomp.h"

GAME_FN(0x570b70, CDECLCALL, uint32_t, Player_CanSummonSpecially, (uint32_t param_1, uint32_t param_2)) {
    if (CALL(Card_IsSpecialSummonOnly, param_2) == 0) return 1;
    return CALL(Card_IsToon, param_2) != 0 && CALL(Player_HasToonWorld, param_1) != 0;
}
