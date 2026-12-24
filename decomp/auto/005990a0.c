#include "../decomp.h"

/* sums masked table values for active entries across two configurations */
GAME_FN(0x5990a0, CDECLCALL, uint32_t, sub_5990a0_5990a0, (uint32_t param_1)) {
    uint32_t sum = 0;

    for (uint32_t outer = 0; outer < 2; outer++) {
        uint32_t off = 0;
        for (int32_t inner = 0; inner < 5; inner++, off += 0x90) {
            if (CALL_CDECL(0x56a140, param_1, outer, (uint32_t)inner) != 0) {
                uint32_t idx = (outer & 1) * 0xd44 + off;
                if (param_1 == outer ||
                    (*(uint8_t *)(0xa55d7a + idx) & 2) != 0) {
                    uint32_t value = (uint32_t)(*(uint16_t *)(0xa55d74 + idx) & 0xfff);
                    sum += CALL_CDECL(0x4026c0, value) & 0xffff;
                }
            }
        }
    }

    return sum;
}
