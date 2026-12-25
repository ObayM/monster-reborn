#include "../decomp.h"

GAME_FN(0x5b3b50, CDECLCALL, uint32_t, Cpu_PickTriggered, (uint32_t value)) {
    uint32_t entry = ADDR(Cpu_Responses);
    do {
        if (CALL(Cpu_TryResponse, value, entry, 0) != 0) {
            return 1;
        }
        entry += 8;
    } while ((int32_t)entry < (int32_t)0x5dd308);
    return 0;
}
