#include "../decomp.h"

/* Returns whether sub_5afe90 reports a positive result for bit 0 of the byte at param+2. */
GAME_FN(0x5b48f0, CDECLCALL, uint32_t, sub_5b48f0_5b48f0, (uint8_t *param)) {
    uint32_t flag = (uint32_t)(param[2] & 1);
    int32_t result = (int32_t)CALL_CDECL(0x5afe90, flag);
    return result > 0;
}
