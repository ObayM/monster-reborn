#include "../decomp.h"

/* sends message 0x86 unless 56c460 protects the place from this card */
GAME_FN(0x574810, CDECLCALL, uint32_t, Message6_574810, (uint32_t player, uint32_t card, uint32_t place, uint32_t a))
{
    uint32_t kind = card & 0xe000;
    if ((kind == 0x4000 || kind == 0x8000 || !kind && (uint16_t)CALL(Card_Type, card) == 0x16) && CALL(Monster_IgnoresSpells, place & 0xff, place >> 8 & 0xff)) return 0;
    CALL(Event_Post_5b9170, player ? 0x8086 : 0x86, card, place, a);
    return 1;
}
