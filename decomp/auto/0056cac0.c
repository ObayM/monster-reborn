#include "../decomp.h"

/* searches the per-side table for an entry whose low 12 bits match param_2, then copies it */
GAME_FN(0x56cac0, CDECLCALL, uint32_t, sub_56cac0, (uint32_t param_1, uint32_t param_2, uint32_t *param_3)) {
    uint32_t side = param_1 & 1;
    uint8_t count = *(uint8_t *)(Player_GraveCount + side * 0xd44);
    int32_t i = (int32_t)count - 1;

    if (i >= 0) {
        uint32_t *p = (uint32_t *)(Player_Grave + 4 * ((uint32_t)i + side * 0x351));
        while (i >= 0) {
            if ((*p & 0xfff) == (param_2 & 0xffff)) {
                CALL(CopyWord_5675c0, param_3, p);
                return 1;
            }
            --i;
            --p;
        }
    }
    return 0;
}
