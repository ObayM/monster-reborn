#include "../decomp.h"

/* 56cef0 with the command's player and card */
GAME_FN(0x573790, CDECLCALL, uint32_t, Command_573790, (void))
{
    uint32_t card = GAME_VAR(uint16_t, 0xa550a4) << 16 | GAME_VAR(uint16_t, 0xa550a2), player = GAME_VAR(uint16_t, 0xa550a0) >> 15;
    card = (card & 0xfffff000) | (CALL_CDECL(0x402460, card & 0xfff) & 0xfff);
    CALL_CDECL(0x56cef0, player, &card);
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
