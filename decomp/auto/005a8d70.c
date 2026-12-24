#include "../decomp.h"

/* goes on with the first question that is still open; 0 if there is none */
GAME_FN(0x5a8d70, CDECLCALL, uint32_t, Update_5a8d70, (void))
{
    uint32_t waiting = GAME_VAR(uint32_t, 0xa58260);
    if (waiting & 0x20000) { if (CALL_CDECL(0x5a8b00)) GAME_VAR(uint32_t, 0xa58260) &= ~0x20000u; return 1; }
    if (waiting & 0x8000) { if (CALL_CDECL(0x5a8be0)) GAME_VAR(uint32_t, 0xa58260) &= ~0x8000u; return 1; }
    if (waiting & 0x200) { if (CALL_CDECL(0x5986a0)) GAME_VAR(uint32_t, 0xa58260) &= ~0x200u; return 1; }
    if (waiting & 0x80000) { if (CALL_CDECL(0x5a8c90)) GAME_VAR(uint32_t, 0xa58260) &= ~0x80000u; return 1; }
    return 0;
}
