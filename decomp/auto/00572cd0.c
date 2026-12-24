#include "../decomp.h"

/* finds a card with 56cac0, shows it moving and puts it where 568c00 does */
GAME_FN(0x572cd0, CDECLCALL, uint32_t, Command_572cd0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, 0xa550a0) >> 15, id = CALL_CDECL(0x402460, GAME_VAR(uint16_t, 0xa550a2)), step = GAME_VAR(uint32_t, 0xa558ac) & 0x7f;
    if (step > 1) { CALL_CDECL(0x5674a0, 0xa558b0); CALL_CDECL(0x568c00, player, 0xa558b0); }
    if (step > 1 || step == 1 && !CALL_CDECL(0x56cac0, player, id, 0xa558b0)) return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
    if (step) { uint16_t to = player | 0x1a, from = player | 0x805c; CALL_CDECL(0x56c870, player, 0xa558b0); CALL_CDECL(0x40cdb0, GAME_VAR(uint32_t, 0xa558b0) & 0xfff, &from, &to); }
    uint32_t state = GAME_VAR(uint32_t, 0xa558ac);
    return GAME_VAR(uint32_t, 0xa558ac) = (state & ~0x7fu) | ((state + 1) & 0x7f);
}
