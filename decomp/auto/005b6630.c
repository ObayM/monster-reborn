#include "../decomp.h"

GAME_FN(0x5b6630, CDECLCALL, uint32_t, Cpu_PlayBeforeBattle, (uint32_t param_1)) {
    uint8_t *entry = (uint8_t *)ADDR(Cpu_PlayMain);
    do {
        if (CALL(Cpu_TryPlay, param_1, entry) != 0) {
            return 1;
        }
        entry += 8;
    } while ((int32_t)entry < 0x5dd850);
    return 0;
}
