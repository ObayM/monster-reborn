#include "../cards.h"

/* Nobody has attacked yet, works out who can. */
GAME_FN(0x570cf0, CDECLCALL, uint32_t, Command_StartBattle, (void))
{
    uint32_t player = EVENTS.current.player;
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) == 0x80)
        CALL(AttackDisplay_Begin, player);
    for (uint32_t place = 0; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if ((uint16_t)CALL(Card_Kind, spot->card.id) == KIND_CHTHONIAN_EMPEROR_DRAGON)
            GAME_VAR(uint8_t, ADDR(Place_FlagsHigh) + (player & 1) * SIDE + place * 0x90) |= 2;    /* the ready bit */
    }
    PLAYER_OF(player)->has_attacked = 0;
    CALL(Player_UpdateAttackers, ADDR(Player_LifePoints), player, 0, 1);
    return Command_State &= ~0x4000u;
}
