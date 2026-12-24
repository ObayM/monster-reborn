#include "../decomp.h"

/* tests bit 1 of field at offset 2 via helper 0x5afe90 and reports whether the result is negative */
GAME_FN(0x5b5100, CDECLCALL, uint32_t, sub_5b5100_5b5100, (uint8_t *param_1)) {
    uint32_t arg = (uint32_t)(param_1[2] & 1);
    int32_t r = (int32_t)CALL_CDECL(0x5afe90, arg);
    return (uint32_t)(r < 0);
}
