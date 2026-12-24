#include "../decomp.h"

/* checks several card/player conditions for the given player and card id */
GAME_FN(0x5b0540, CDECLCALL, uint32_t, Player_CheckCardConditions_5b0540, (uint32_t player, int32_t id)) {
    if (CALL_CDECL(0x569300, player, id) != 0) {
        return 1;
    }
    if (CALL_CDECL(0x56d2c0, player, id) != 0) {
        return 1;
    }
    if (CALL_CDECL(0x56cbd0, player, id) != 0) {
        return 1;
    }
    return CALL_CDECL(0x569300, player, id) != 0;
}
