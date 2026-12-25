#include "../decomp.h"

GAME_FN(0x5a8d70, CDECLCALL, uint32_t, Pending_RunNext, (void))
{
    uint32_t waiting = GAME_VAR(uint32_t, Pending_Questions);
    if (waiting & 0x20000) { if (CALL(Pending_AskCost)) GAME_VAR(uint32_t, Pending_Questions) &= ~0x20000u; return 1; }
    if (waiting & 0x8000) { if (CALL(Pending_AskTarget)) GAME_VAR(uint32_t, Pending_Questions) &= ~0x8000u; return 1; }
    if (waiting & 0x200) { if (CALL(Chain_Ask)) GAME_VAR(uint32_t, Pending_Questions) &= ~0x200u; return 1; }
    if (waiting & 0x80000) { if (CALL(Pending_RunEffect)) GAME_VAR(uint32_t, Pending_Questions) &= ~0x80000u; return 1; }
    return 0;
}
