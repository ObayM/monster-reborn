#include "../decomp.h"

/* on its own monsters */
GAME_FN(0x5b35a0, CDECLCALL, uint32_t, Cpu_UseBeforeLost, (uint16_t *card, uint32_t arg)) {
    if (arg == 0) {
        return 0;
    }
    if (CALL(Effect_CountTargetsOf, card, (uint32_t)(((uint8_t *)card)[2] & 1)) == 0) {
        return 0;
    }
    return CALL(Cpu_IsAboutToLose, card, arg);
}
