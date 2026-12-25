#include "../decomp.h"

GAME_FN(0x5685c0, CDECLCALL, uint32_t, Card_IsUnplayable, (uint32_t param_1)) {
    uint32_t id = CALL(Card_Kind, param_1) & 0xffff;
    if ((int32_t)id >= 0x605 && (int32_t)id <= 0x608) {
        return 1;
    }
    if (CALL(Player_HasMark, 0, 0x520) != 0) {
        return 1;
    }
    return CALL(Card_IsProhibited, param_1, 0xffffffff);
}
