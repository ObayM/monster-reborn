#include "../decomp.h"

/* Scans one of two six-entry tables for an active, non-flagged entry */
GAME_FN(0x5b1f10, CDECLCALL, uint32_t, sub_5b1f10, (uint8_t *param_1)) {
    if ((GAME_VAR(uint8_t, 0xa577fa) & 0xe) == 0xa) {
        uint32_t a = (0xffffffffu - (uint32_t)(param_1[2] & 1)) & 1u;
        uint8_t *p = (uint8_t *)(SpellPlace_Flags + a * 0xd44);
        int i;

        for (i = 5; i <= 10; i++) {
            if ((*(uint32_t *)(p - 6) & 0xfff) != 0 && (p[1] & 4) == 0) {
                return 1;
            }
            p += 0x90;
        }
    }
    return 0;
}
