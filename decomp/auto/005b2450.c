#include "../decomp.h"

/* scans entries of a table against a flag byte, else checks sign of sub_5afe90 */
GAME_FN(0x5b2450, CDECLCALL, uint32_t, sub_5b2450_5b2450, (uint32_t param_1)) {
    uint32_t count = (GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f;
    int32_t i = 0;

    if ((int32_t)count > 0) {
        uint32_t entry = 0xa55ca8;
        do {
            uint8_t b = *(uint8_t *)(0xa55c96 + (uint32_t)i);
            if (b >= 5 && b <= 7) {
                uint8_t p = *(uint8_t *)(param_1 + 2);
                uint8_t q = *(uint8_t *)(entry + 1);
                if (((p ^ q) & 1) == 0) {
                    return 0;
                }
            }
            i++;
            entry += 4;
        } while (i < (int32_t)count);
    }

    uint32_t r = CALL_CDECL(0x5afe90, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1));
    return (int32_t)r < 0 ? 1u : 0u;
}
