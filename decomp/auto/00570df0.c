#include "../decomp.h"

/* starts phase 0xc and ends the command */
GAME_FN(0x570df0, CDECLCALL, uint32_t, Command_570df0, (void))
{
    uint32_t card = GAME_VAR(uint16_t, 0xa550a2);
    uint8_t turn = GAME_VAR(uint8_t, 0xa577fa);
    if (!(turn & 0x10) || !((GAME_VAR(uint8_t, 0xa54e5c) ^ turn) & 1)) { GAME_VAR(uint16_t, 0xa55d6e) = 0; GAME_VAR(uint16_t, 0xa56ab2) = 0; if (card) { uint32_t id = CALL_CDECL(0x402460, 0x246); CALL_CDECL(0x56aca0, 0xb00 | (GAME_VAR(uint8_t, 0xa577fa) & 1), id, 1); } GAME_VAR(uint16_t, 0xa577fc) &= 0xff00; GAME_VAR(uint16_t, 0xa577fa) = GAME_VAR(uint8_t, 0xa577fa) | 0xc00; }
    GAME_VAR(uint32_t, 0xa577ec) &= ~3u;
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
