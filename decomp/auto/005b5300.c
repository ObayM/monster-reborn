#include "../cards.h"

/* is it worth it for the computer to take over the monster 40cab0 has: stronger than everything the opponent has, or one it can do something with */
GAME_FN(0x5b5300, CDECLCALL, uint32_t, WorthTaking_5b5300, (uint8_t *card))
{
    int a, b;
    if ((int)CALL_CDECL(0x5af5a0, OWNER(card), EFFECT_ID(card), 0) < 0) return 0;
    uint32_t *there = (uint32_t *)CALL_CDECL(0x40cab0), id = *there & 0xfff;
    CALL_CDECL(0x5aff10, 1 - OWNER(card), &a, &b, 1);
    if ((uint16_t)CALL_CDECL(0x4027b0, id) <= 0x6a4 || (int)(CALL_CDECL(0x4027b0, id) & 0xffff) <= (a > b ? a : b)) {
        if ((uint16_t)CALL_CDECL(0x402740, id) != 1 || CALL_CDECL(0x567620, id, -1)) return 0;
    }
    return OWNER(card) == (*there >> 12 & 1) || !CALL_CDECL(0x5ae8f0, id);
}
