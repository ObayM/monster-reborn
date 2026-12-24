#include "../decomp.h"

/* compares two values via sub_402800, returning their low-16-bit difference */
GAME_FN(0x465480, CDECLCALL, uint32_t, sub_465480_465480, (uint32_t *param_1, uint32_t *param_2)) {
    uint32_t v1 = *param_1;
    uint32_t v2 = *param_2;
    uint32_t a = CALL_CDECL(0x402800, v2) & 0xffff;
    uint32_t b = CALL_CDECL(0x402800, v1) & 0xffff;
    return a - b;
}
