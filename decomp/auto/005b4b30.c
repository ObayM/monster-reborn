#include "../decomp.h"

GAME_FN(0x5b4b30, CDECLCALL, uint32_t, Cpu_WantsLimiterRemoval, (uint8_t *card)) {
    uint32_t sel = card[2] & 1;
    int32_t r = (int32_t)CALL(Effect_CountTargetsOf, card, sel);
    return (uint32_t)(r > 1);
}
