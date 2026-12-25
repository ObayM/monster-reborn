#include "../decomp.h"

GAME_FN(0x589400, CDECLCALL, uint16_t, Run_EnemyController, (uint32_t param_1)) {
    uint8_t *base = (uint8_t *)param_1;
    if ((*(uint8_t *)(base + 4) & 4) != 0) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, base, 0, &param_1) != 0) {
        uint32_t v = param_1;
        uint32_t lo = v & 0xff;
        uint32_t hi = (v >> 8) & 0xff;
        if ((*(uint8_t *)(ADDR(Place_Flags) + hi * 144 + (v & 1) * 3396) & 1) == 0) {
            CALL(Effect_SwitchPosition, base, lo, hi, 0, 0);
        }
    }
    return 0;
}
