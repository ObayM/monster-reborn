#include "../decomp.h"

/* returns 1 if any 8-byte entry in the two tables matches, after an initial card filter */
GAME_FN(0x5b3b90, CDECLCALL, uint32_t, sub_5b3b90, (uint32_t param_1, uint16_t *param_2)) {
    uint32_t bits = (uint32_t)param_2[1];
    if ((((bits >> 14) & 1) ^ (bits & 1)) == param_1) {
        if (CALL_CDECL(0x402690, (uint32_t)param_2[0]) == 0) {
            if ((uint16_t)CALL_CDECL(0x4022e0, (uint32_t)param_2[0]) != 0x590) {
                return 0;
            }
        }
    }
    for (uint32_t entry = 0x5dd308; entry < 0x5dd3c8; entry += 8) {
        if (CALL_CDECL(0x5b3620, param_1, entry, param_2) != 0) {
            return 1;
        }
    }
    for (uint32_t entry = 0x5dd0a8; entry < 0x5dd308; entry += 8) {
        if (CALL_CDECL(0x5b3620, param_1, entry, param_2) != 0) {
            return 1;
        }
    }
    return 0;
}
