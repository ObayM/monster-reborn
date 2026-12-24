#include "../decomp.h"

/* checks a per-flag/row table entry and dispatches to Bits_Get20 or sub_402690 */
GAME_FN(0x579bc0, CDECLCALL, uint32_t, sub_579bc0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t a = param_2 & 1;
    uint32_t u = (param_2 >> 8) & 0xff;
    uint32_t base = 3396 * a + 144 * u;
    uint32_t value = (uint32_t)*(uint16_t *)(0xa55d74 + base) & 0xfff;

    if (value == 0) return 0;
    if ((int32_t)u < 5) return 0;
    if ((int32_t)u >= 10) return 0;

    if (*(uint8_t *)(0xa55d7a + base) & 2) {
        uint32_t r = CALL_CDECL(0x4025d0, value);
        return ((r & 0xffff) == 0x15) ? 1 : 0;
    }
    return (CALL_CDECL(0x402690, value) == 0) ? 1 : 0;
}
