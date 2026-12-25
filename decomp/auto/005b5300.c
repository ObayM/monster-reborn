#include "../cards.h"

/* is it worth it for the computer to take over the monster 40cab0 has: stronger than everything the opponent has, or one it can do something with */
GAME_FN(0x5b5300, CDECLCALL, uint32_t, WorthTaking_5b5300, (uint8_t *card))
{
    int a, b;
    if ((int)CALL(sub_5af5a0, OWNER(card), EFFECT_ID(card), 0) < 0) return 0;
    uint32_t *there = (uint32_t *)CALL(Table_GetEntry), id = *there & 0xfff;
    CALL(sub_5aff10, 1 - OWNER(card), &a, &b, 1);
    if ((uint16_t)CALL(Card_Attack, id) <= 0x6a4 || (int)(CALL(Card_Attack, id) & 0xffff) <= (a > b ? a : b)) {
        if ((uint16_t)CALL(Card_Frame, id) != 1 || CALL(Card_IsSpecial_567620, id, -1)) return 0;
    }
    return OWNER(card) == (*there >> 12 & 1) || !CALL(InList_5ae8f0, id);
}
