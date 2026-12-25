#include "../cards.h"

/* summons the monster from the hand to the opponent's side and takes the chosen one for it */
GAME_FN(0x5906b0, CDECLCALL, uint16_t, Effect_5906b0, (uint8_t *card))
{
    if ((int)CALL(Grave_FindCopy, OWNER(card), FIELD(uint16_t, card, 4) >> 5 & 0xff) < 0 || CALL(Field_FindFreeSpellZone, OWNER(card)) == ~0u) return 0;
    if (!CALL(Effect_TargetIsThere, card, 0, 0)) return 0;
    uint32_t place = CALL(Effect_GetTarget, card, 0), player = place & 0xff, i = place >> 8 & 0xff;
    if (player == OWNER(card) || !ID(PLACE(player, i)) || !(PLACE(player, i)[6] & 2)) return 0;
    uint32_t to = CALL(Field_FindFreeSpellZone, OWNER(card));
    CALL(Event_PutOnField, OWNER(card), 0xe, FIELD(uint16_t, card, 4) >> 5 & 0xff, OWNER(card), to, 1, 0);
    CALL(Place_LinkEquip, OWNER(card), (to & 0xff) << 8 | OWNER(card), i << 8 | player);
    return 0;
}
