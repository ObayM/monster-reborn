#include "../decomp.h"

/* 5b4890, and 569bf0 finds something for the opponent */
GAME_FN(0x5b4f70, CDECLCALL, uint32_t, Check_5b4f70, (uint8_t *card, uint32_t a))
{
    if (!CALL(sub_5b4890, card, a)) return 0;
    return (int32_t)CALL(CountMatching_569bf0, 1 - (card[2] & 1), 0xa) > 0;
}
