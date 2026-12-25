#include "../cards.h"

/* the end of two cards that tribute a monster: 0x3ab takes its attack from the opponent, 0x5ab calls 579930 */
GAME_FN(0x587950, CDECLCALL, uint16_t, Effect_587950, (uint8_t *card))
{
    uint32_t place;
    if (card[4] & 4 || !CALL(sub_583470, card, 0, &place)) return 0;
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    if (!ID(PLACE(player, i)) || !(PLACE(player, i)[6] & 2)) return 0;
    uint32_t attack = CALL(Monster_Attack, player, i);
    switch (KIND(EFFECT_ID(card))) {
    case 0x3ab:
        CALL(sub_579810);
        CALL(BitFlag_Test, card, player, i);
        CALL(sub_5784e0, 1 - OWNER(card), attack);
        send_message(EFFECT_AT(card) << 15 | 0x43, attack, 1, 0);
        CALL(sub_598590, TURN_OF, 0x10, player << 16 | (attack & 0xffff));
        CALL(sub_579890);
        break;
    case 0x5ab:
        CALL(BitFlag_Test, card, player, i);
        CALL(Player_SetFlagBit_579930, OWNER(card), 1, 1);
    }
    return 0;
}
