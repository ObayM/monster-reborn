#include "../decomp.h"

GAME_FN(0x5b4f70, CDECLCALL, uint32_t, Cpu_WantsInsectBarrier, (uint8_t *card, uint32_t a))
{
    if (!CALL(Cpu_HasNoCopyOut, card, a)) return 0;
    return (int32_t)CALL(Field_CountRace, 1 - (card[2] & 1), 0xa) > 0;
}
