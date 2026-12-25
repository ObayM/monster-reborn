#include "../decomp.h"

/* at least five by 56cdc0, and 599e30 finds something */
GAME_FN(0x581b30, CDECLCALL, uint32_t, Check_581b30, (uint8_t *card))
{
    if ((int32_t)CALL(sub_56cdc0, card[2] & 1) < 5) return 0;
    uint32_t kind = CALL(Card_GetId, FIELD(uint16_t, card, 0));
    return CALL(Selection_Build, card[2] & 1, kind, 0) != 0;
}
