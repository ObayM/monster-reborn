#include "../decomp.h"

/* returns 1 when arg3 == 0 and bits 6..11 of the word at arg1+2 are 5, 6 or 7 */
GAME_FN(0x582c40, CDECLCALL, uint32_t, sub_582c40, (uint8_t *param_1, uint32_t param_2, int32_t param_3)) {
    if (param_3 == 0) {
        uint32_t u = (uint32_t)*(uint16_t *)(param_1 + 2);
        u = (u >> 6) & 0x3f;
        if ((int32_t)u >= 5 && (int32_t)u <= 7) {
            return 1;
        }
    }
    return 0;
}
