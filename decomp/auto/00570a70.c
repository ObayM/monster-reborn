#include "../decomp.h"

GAME_FN(0x570a70, CDECLCALL, uint32_t, Player_CanNormalSummon, (uint32_t side)) {
    uint32_t flags = GAME_VAR(uint32_t, ADDR(Player_State) + (side & 1) * 0xd44);
    if (flags & 0x100000) {
        return 0;
    }
    if (CALL(Field_CountActive, side, 0x592) != 0) {
        return 0;
    }
    return CALL(Field_CountActiveBoth, 0x5f6) == 0;
}
