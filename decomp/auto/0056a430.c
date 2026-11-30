#include "../decomp.h"

/* returns 1 if the check at 0x402700 yields 2, or a slot 5..9 in the selected side's table has no low-12-bit value; else 0 */
GAME_FN(0x56a430, CDECLCALL, uint32_t, sub_56a430_56a430, (uint32_t param_1, uint32_t param_2)) {
    uint16_t r = (uint16_t)CALL_CDECL(0x402700, param_2);
    if (r != 2) {
        uint32_t side = param_1 & 1;
        uint32_t *p = (uint32_t *)(0xa56044 + side * 3396);
        int32_t i = 5;
        while ((*p & 0xfff) != 0) {
            i++;
            p = (uint32_t *)((uint8_t *)p + 0x90);
            if (i >= 10) {
                return 0;
            }
        }
    }
    return 1;
}
