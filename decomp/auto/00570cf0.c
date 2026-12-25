#include "../decomp.h"

/* Nobody has attacked yet, works out who can. */
GAME_FN(0x570cf0, CDECLCALL, uint32_t, Command_StartBattle, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, side = player * 0xd44;
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) == 0x80) CALL(AttackDisplay_Begin, player);
    for (uint32_t i = 0; i < 5; i++) if ((uint16_t)CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + side + i * 0x90) & 0xfff) == 0x538) GAME_VAR(uint8_t, ADDR(Place_FlagsHigh) + side + i * 0x90) |= 2;
    GAME_VAR(uint16_t, ADDR(Player_Attacked) + side) = 0;
    CALL(Player_UpdateAttackers, ADDR(Player_LifePoints), player, 0, 1);
    return Command_State &= ~0x4000u;
}
