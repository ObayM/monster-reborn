#include "../decomp.h"

GAME_FN(0x58b3d0, CDECLCALL, uint16_t, Run_SpearCretin, (uint8_t *card, uint32_t a))
{
    if ((FIELD(uint16_t, card, 2) & 0x3000) != 0x2000) return 0;
    return CALL(Run_ReviveForBoth, card, a);
}
