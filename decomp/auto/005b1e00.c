#include "../decomp.h"

/* returns whether the object is not eligible for the special low-value condition */
GAME_FN(0x5b1e00, CDECLCALL, uint32_t, sub_5b1e00, (uint8_t *param_1)) {
    uint32_t bit = param_1[0x2] & 1;
    int32_t state = (int32_t)CALL(Check_5aef10, bit);

    if (state < 2) {
        bit = param_1[0x2] & 1;
        if ((&GAME_VAR(uint16_t, Player_LifePoints))[bit * 0x6a2] > 1000) {
            if (*(uint16_t *)(param_1 + 0x10) < 0x5dc) {
                return 0;
            }
        }
    }
    return 1;
}
