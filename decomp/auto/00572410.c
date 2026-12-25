#include "../decomp.h"

/* 5690d0 with the command's player and card */
GAME_FN(0x572410, CDECLCALL, uint32_t, Command_572410, (void))
{
    uint32_t card = GAME_VAR(uint16_t, 0xa550a4) << 16 | GAME_VAR(uint16_t, 0xa550a2), player = GAME_VAR(uint16_t, 0xa550a0) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_GetIntID, card & 0xfff) & 0xfff);
    CALL(Table_FindAndRemove, player, &card);
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
