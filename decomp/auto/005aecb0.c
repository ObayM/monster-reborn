#include "../decomp.h"

GAME_FN(0x5aecb0, CDECLCALL, uint32_t, Cpu_CanTribute, (uint32_t player, uint32_t side, uint32_t place, int32_t for_summon)) {
    if (for_summon != 0) {
        return CALL(Place_CanTributeForSummon, player, side, place);
    }
    return CALL(Place_CanTribute, player, side, place);
}
