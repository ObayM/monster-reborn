#include "../types/events.h"

/* unless the monster there ignores this spell */
GAME_FN(0x574810, CDECLCALL, uint32_t, Place_AddLinkFrom, (uint32_t player, uint32_t card, uint32_t spot, uint32_t link)) {
    uint32_t type_bits = card & 0xe000;
    if ((type_bits == 0x4000 || type_bits == 0x8000 || (!type_bits && (uint16_t)CALL(Card_Type, card) == TYPE_SPELL))
        && CALL(Monster_IgnoresSpells, spot & 0xff, spot >> 8 & 0xff))
        return 0;
    CALL(Event_Post, EVENT_OF(player, EVENT_ADD_LINK), card, spot, link);
    return 1;
}
