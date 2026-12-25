#include "../decomp.h"

GAME_FN(0x5b4860, CDECLCALL, uint32_t, Cpu_HasOpponentsTarget, (uint8_t *card)) {
    int32_t r = (int32_t)CALL(Effect_CountTargetsOf, card, 1u - (card[2] & 1u));
    return (r > 0) ? 1u : 0u;
}
