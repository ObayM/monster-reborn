#include "../types/duel.h"

/* can the hand card be used from where it lies: builds the Effect for Effect_CanUseSet word by word */
GAME_FN(0x57edd0, CDECLCALL, uint32_t, Hand_CanUseCard, (uint32_t player, int32_t hand_index, uint32_t id))
{
    uint16_t request[10];   /* an Effect, laid out as words */
    uint32_t who = player & 1;
    uint32_t word;
    uint32_t serial;
    int i;

    request[0] = (uint16_t)id;
    for (i = 3; i < 10; i++) request[i] = 0;
    request[1] = (uint16_t)(0x16 | who);    /* from: PLACE_HAND, the player in its low bit */
    word = GAME_VAR(uint32_t, ADDR(Player_Hand) + ((uint32_t)hand_index + who * 0x351) * 4);
    serial = Card_Serial(word);
    request[2] = (uint16_t)(serial << 5);   /* flags: the card's serial number */
    return CALL(Effect_CanUseSet, (uint32_t)request, 0);
}
