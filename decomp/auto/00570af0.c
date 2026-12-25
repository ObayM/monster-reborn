#include "../decomp.h"

GAME_FN(0x570af0, CDECLCALL, uint32_t, Player_CanSpecialSummonTokens, (uint32_t param_1)) {
    if ((GAME_VAR(uint32_t, ADDR(Player_State) + (param_1 & 1) * 0xd44) & 0x200000) != 0) {
        return 0;
    }
    if (CALL(Field_CountActiveBoth, 0x5e6) != 0) {
        return 0;
    }
    return CALL(Field_CountActiveBoth, 0x5f6) == 0;
}
