#include "../decomp.h"

GAME_FN(0x5b35e0, CDECLCALL, uint32_t, Cpu_UseBeforeLostOnOpponent, (uint16_t *card, uint32_t arg2)) {
    if (arg2 == 0) {
        return 0;
    }
    if (CALL(Effect_CountTargetsOf, card, 1u - (FIELD(uint8_t, card, 2) & 1)) == 0) {
        return 0;
    }
    return CALL(Cpu_IsAboutToLose, card, arg2);
}
