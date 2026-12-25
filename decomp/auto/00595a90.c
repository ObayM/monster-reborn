#include "../decomp.h"

GAME_FN(0x595a90, CDECLCALL, uint32_t, Ask_SpearCretin, (uint8_t *card, uint32_t a))
{
    if ((FIELD(uint16_t, card, 2) & 0x3000) != 0x2000) return 1;
    return CALL(Ask_GraveCardForBoth, card, a);
}
