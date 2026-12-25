#include "../decomp.h"

GAME_FN(0x58a660, CDECLCALL, uint32_t, Run_SolomonsLawbook, (uint32_t param_1)) {
    uint8_t *p = (uint8_t *)param_1;
    uint32_t r;
    if ((p[4] & 4) == 0) {
        r = CALL(Player_ChangeFlag, (uint32_t)(p[2] & 1), 2u, 1u);
    } else {
        r = param_1;
    }
    return r & 0xffff0000u;
}
