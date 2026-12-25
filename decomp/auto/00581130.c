#include "../decomp.h"

GAME_FN(0x581130, CDECLCALL, uint32_t, CanUse_MagicalHats, (uint8_t *card, uint32_t a, uint32_t b))
{
    uint8_t turn = GAME_VAR(uint8_t, Duel_Phase);
    if (b || !((card[2] ^ turn) & 1) || (turn & 0xe) != 6) return 0;
    if ((int32_t)CALL(Field_CountFreeZones, card[2] & 1) < 2) return 0;
    if ((int32_t)CALL(Selection_Build, card[2] & 1, 0x3b1, 0) < 2) return 0;
    return CALL(Player_CanSpecialSummon, card[2] & 1) != 0;
}
