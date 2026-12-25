#include "../decomp.h"

/* ends a player's turn */
GAME_FN(0x570cf0, CDECLCALL, uint32_t, Command_570cf0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15, side = player * 0xd44;
    if ((GAME_VAR(uint32_t, Duel_Seats) & 0x180) == 0x80) CALL(sub_413a90, player);
    for (uint32_t i = 0; i < 5; i++) if ((uint16_t)CALL(Card_Kind, GAME_VAR(uint16_t, Place_Card + side + i * 0x90) & 0xfff) == 0x538) GAME_VAR(uint8_t, 0xa55d7b + side + i * 0x90) |= 2;
    GAME_VAR(uint16_t, Player_Attacked + side) = 0;
    CALL(Player_UpdateAttackers, 0xa55d64, player, 0, 1);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
