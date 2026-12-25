#include "../decomp.h"

GAME_FN(0x5b4e30, CDECLCALL, uint32_t, Cpu_WantsGroundCollapse, (uint8_t *card))
{
    return (int32_t)CALL(Field_CountFreeZones, 1 - (card[2] & 1)) >= 2;
}
