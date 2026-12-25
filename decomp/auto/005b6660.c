#include "../decomp.h"

GAME_FN(0x5b6660, CDECLCALL, uint32_t, Cpu_PlayLimiterRemoval, (uint32_t param_1)) {
    int32_t p = ADDR(Cpu_PlayInBattle);
    do {
        if (CALL(Cpu_TryPlay, param_1, (uint32_t)p) != 0) {
            return 1;
        }
        p += 8;
    } while (p < 0x5dd858);
    return 0;
}
