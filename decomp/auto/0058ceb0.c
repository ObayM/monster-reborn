#include "../decomp.h"

/* 5ada20 for the chosen card if it's still in pile 0xe */
GAME_FN(0x58ceb0, CDECLCALL, uint16_t, Effect_58ceb0, (uint8_t *card))
{
    if (card[4] & 4 || !CALL(Field_CountFreeZones, card[2] & 1) || !CALL(Player_CanSpecialSummon, card[2] & 1)) return 0;
    uint32_t chosen = FIELD(uint16_t, card, 0x12) << 16 | FIELD(uint16_t, card, 0x10), at = CALL(Card_FindLocation, chosen & 0xff);
    if ((at >> 8 & 0xff) != 0xe) return 0;
    uint32_t there = CALL(Card_At, at & 0xff, 0xe, at >> 16);
    CALL(Summon_Special, chosen >> 8 & 1, there, 1, chosen >> 13 & 1, 0x20, 0xe, at & 0xff);
    return 0;
}
