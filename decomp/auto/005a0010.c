#include "../decomp.h"

GAME_FN(0x5a0010, CDECLCALL, uint32_t, Menu_CanViewPile, (uint32_t param_1, uint32_t param_2)) {
    uint32_t idx = param_2 - 12;
    uint32_t r;
    if (idx > 3) {
        return idx & 0xffff0000u;
    }
    if (idx == 2 || idx == 3) {
        return 0x1000;
    }
    if (idx == 1) {
        r = CALL(Duel_CanViewAll);
        if (r == 0) {
            return 0;
        }
    }
    {
        uint32_t flag = (uint8_t)(~GAME_VAR(uint8_t, Duel_Seats)) & 1;
        r = param_1;
        if (param_1 == flag) {
            r = CALL(Duel_CanViewAll);
            if (r == 0) {
                return 0;
            }
        }
        return (r & 0xffff0000u) | 0x1000;
    }
}
