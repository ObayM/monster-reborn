#include "../cards.h"

/* Ring of Destruction and Offerings to the Doomed, each with its price */
GAME_FN(0x587950, CDECLCALL, uint16_t, Run_DestroyFaceUp, (uint8_t *card))
{
    uint32_t place;
    if (card[4] & 4 || !CALL(Effect_TargetIsThere, card, 0, &place)) return 0;
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    if (!ID(PLACE(player, i)) || !(PLACE(player, i)[6] & 2)) return 0;
    uint32_t attack = CALL(Monster_Attack, player, i);
    switch (KIND(EFFECT_ID(card))) {
    case 0x3ab:
        CALL(Trigger_Hold);
        CALL(Place_DestroyBy, card, player, i);
        CALL(Player_TakeDamage, 1 - OWNER(card), attack);
        send_message(EFFECT_AT(card) << 15 | 0x43, attack, 1, 0);
        CALL(Trigger_Post, TURN_OF, 0x10, player << 16 | (attack & 0xffff));
        CALL(Trigger_Release);
        break;
    case 0x5ab:
        CALL(Place_DestroyBy, card, player, i);
        CALL(Player_ChangeFlag, OWNER(card), 1, 1);
    }
    return 0;
}
