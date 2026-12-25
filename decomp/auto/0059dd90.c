#include "../decomp.h"

GAME_FN(0x59dd90, CDECLCALL, uint32_t, Effect_CanActivate, (uint16_t *p, uint32_t a2, uint32_t a3)) {
    int32_t idx = (int32_t)CALL(Effect_Find, (uint32_t)*p);
    if (idx < 0) {
        return 0;
    }
    uint32_t fnB = GAME_VAR(uint32_t, ADDR(Effect_ConditionFn) + idx * 0x18);
    uint32_t fnA = GAME_VAR(uint32_t, ADDR(Effect_TargetFn) + idx * 0x18);
    if (fnB != 0) {
        int32_t r = (int32_t)CALL_CDECL(fnB, p, a2, a3);
        if (r == 0) {
            return 0;
        }
        if (r > 1) {
            return 1;
        }
    }
    if (fnA == 0) {
        return 1;
    }
    for (int32_t i = 0; i < 2; i++) {
        int32_t j = 0;
        do {
            if (CALL_CDECL(fnA, p, (uint32_t)(((j & 0xff) << 8) | (uint32_t)i)) != 0) {
                return 1;
            }
            j++;
        } while (j <= 10);
    }
    return 0;
}
