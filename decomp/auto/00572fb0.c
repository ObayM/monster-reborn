#include "../decomp.h"

/* 56c870 with the command's card */
GAME_FN(0x572fb0, CDECLCALL, uint32_t, Command_572fb0, (void))
{
    uint32_t card = GAME_VAR(uint16_t, 0xa550a4) << 16 | GAME_VAR(uint16_t, 0xa550a2);
    card = (card & 0xfffff000) | (CALL_CDECL(0x402460, card & 0xfff) & 0xfff);
    CALL_CDECL(0x56c870, card >> 12 & 1, &card);
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
