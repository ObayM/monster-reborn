#include "../decomp.h"

/* Checks item flags and counters against a global toggle; returns 1 when all conditions hold. */
GAME_FN(0x583370, CDECLCALL, uint32_t, sub_583370, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    uint16_t flags;
    uint32_t toggle;

    if (param_3 == 0) {
        flags = FIELD(uint16_t, param_1, 0x02);
        if ((flags & 0x0fc0) == 0x0340) {
            toggle = GAME_VAR(uint32_t, 0x00a577fa) & 1u;
            if ((flags & 1u) == 1u - toggle) {
                if ((FIELD(uint8_t, (uint8_t *)&GAME_VAR(uint8_t, 0x00a57854), -(int)(toggle << 4)) & 0x20) != 0) {
                    if (FIELD(uint16_t, param_1, 0x10) < FIELD(uint16_t, param_1, 0x12)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
