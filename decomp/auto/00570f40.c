#include "../decomp.h"

/* starts phase 0xb, 56c180 for a card on the table, and ends the command */
GAME_FN(0x570f40, CDECLCALL, uint32_t, Command_570f40, (void))
{
    uint32_t player = GAME_VAR(uint16_t, 0xa550a0) >> 15, place = GAME_VAR(uint16_t, 0xa550a2);
    uint8_t turn = GAME_VAR(uint8_t, 0xa577fa);
    if (!(turn & 0x10) || !((GAME_VAR(uint8_t, Duel_Seats) ^ turn) & 1)) { GAME_VAR(uint16_t, 0xa577fc) &= 0xff00; GAME_VAR(uint16_t, 0xa577fa) = turn | 0xb00; }; CALL(Monster_MarkAttacked, player, place);
    GAME_VAR(uint32_t, Duel_Flags) &= ~2u;
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
