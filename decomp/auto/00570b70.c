#include "../decomp.h"

GAME_FN(0x570b70, CDECLCALL, uint32_t, Player_CanSummonSpecially, (uint32_t player, uint32_t id)) {
    if (CALL(Card_IsSpecialSummonOnly, id) == 0) {
        return 1;
    }
    return CALL(Card_IsToon, id) != 0 && CALL(Player_HasToonWorld, player) != 0;
}
