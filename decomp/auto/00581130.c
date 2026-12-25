#include "../decomp.h"

/* in the opponent's battle phase, with two free places and two of card 0x3b1 */
GAME_FN(0x581130, CDECLCALL, uint32_t, Check_581130, (uint8_t *card, uint32_t a, uint32_t b))
{
    uint8_t turn = GAME_VAR(uint8_t, 0xa577fa);
    if (b || !((card[2] ^ turn) & 1) || (turn & 0xe) != 6) return 0;
    if ((int32_t)CALL(CountActiveSlots_56a000, card[2] & 1) < 2) return 0;
    if ((int32_t)CALL(Selection_Build, card[2] & 1, 0x3b1, 0) < 2) return 0;
    return CALL(sub_570b40, card[2] & 1) != 0;
}
