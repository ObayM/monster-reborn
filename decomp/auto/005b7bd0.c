#include "../decomp.h"

/* runs the current step from the table at 5efb78; 1 when there are none left */
GAME_FN(0x5b7bd0, CDECLCALL, uint32_t, RunStep_5b7bd0, (void))
{
    if (!GAME_VAR(uint8_t, 0xa577fe) && !GAME_VAR(uint8_t, 0xa577ff)) CALL(MemZero_5bddf0, 0xa579a0, 0x5b4);
    uint32_t fn = GAME_VAR(uint32_t, 0x5efb78 + GAME_VAR(uint8_t, 0xa577fe) * 4);
    if (!fn) { GAME_VAR(uint8_t, 0xa577fe) = 0; return 1; }; if (CALL_CDECL(fn)) GAME_VAR(uint16_t, 0xa577fe) = (uint8_t)(GAME_VAR(uint8_t, 0xa577fe) + 1);
    return 0;
}
