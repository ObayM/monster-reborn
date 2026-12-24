#include "../decomp.h"

/* moves a card to the player's hand by 5690d0 and 568c00, if it's still in the same pile */
GAME_FN(0x5729e0, CDECLCALL, uint32_t, Command_5729e0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, 0xa550a0) >> 15, i = GAME_VAR(uint16_t, 0xa550a2), card;
    uint32_t at = CALL_CDECL(0x5687d0, GAME_VAR(uint16_t, 0xa550a4));
    if ((at >> 8 & 0xff) == i) { card = *(uint32_t *)CALL_CDECL(0x5700f0, at & 0xff, i, at >> 16); CALL_CDECL(0x5690d0, player, &card); CALL_CDECL(0x568c00, player, &card); CALL_CDECL(0x408b20, player); }
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
