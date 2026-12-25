#include "../decomp.h"

/* tries every prepared response in the table until one fires for this trigger */
GAME_FN(0x5b3b50, CDECLCALL, uint32_t, Cpu_PickTriggered, (uint32_t value)) {
    for (uint32_t entry = 0; entry < 76; entry++) {
        if (CALL(Cpu_TryResponse, value, ADDR(Cpu_Responses) + entry * 8, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
