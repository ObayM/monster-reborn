#include "../cards.h"

GAME_FN(0x5b5300, CDECLCALL, uint32_t, Cpu_WantsMonsterReborn, (uint8_t *card))
{
    int a, b;
    if ((int)CALL(Cpu_PickCard, OWNER(card), EFFECT_ID(card), 0) < 0) return 0;
    uint32_t *there = (uint32_t *)CALL(Table_GetEntry), id = *there & 0xfff;
    CALL(Field_GetBestStats, 1 - OWNER(card), &a, &b, 1);
    if ((uint16_t)CALL(Card_Attack, id) <= 0x6a4 || (int)(CALL(Card_Attack, id) & 0xffff) <= (a > b ? a : b)) {
        if ((uint16_t)CALL(Card_Frame, id) != 1 || CALL(Card_HasFlipEffect, id, -1)) return 0;
    }
    return OWNER(card) == (*there >> 12 & 1) || !CALL(Cpu_IsWorthLosing, id);
}
