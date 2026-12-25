#include "../decomp.h"

GAME_FN(0x590b60, CDECLCALL, uint16_t, Run_LastWarrior, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2), side = (place & 1) << 4;
    CALL(Field_DestroyBy, card, ~(1u << ((place >> 1 & 0x1f) + side & 31)) & 0x1fu << side);
    return 0;
}
