#include "../decomp.h"

GAME_FN(0x585130, CDECLCALL, uint16_t, Run_TremendousFire, (uint32_t param)) {
    uint8_t *p = (uint8_t *)param;

    if ((p[4] & 4) == 0) {
        uint32_t bit = p[2] & 1;
        CALL(Player_TakeDamage, 1 - bit, 1000);
        bit = p[2] & 1;
        CALL(Player_TakeDamage, bit, 500);
    }
    return 0;
}
