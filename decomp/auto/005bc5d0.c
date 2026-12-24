#include "../decomp.h"

/* runs the current step from the table at 5efb94; 1 when there are none left */
GAME_FN(0x5bc5d0, CDECLCALL, uint32_t, RunStep_5bc5d0, (void))
{
    uint32_t fn = GAME_VAR(uint32_t, 0x5efb94 + GAME_VAR(uint8_t, 0xa577fe) * 4);
    if (!fn) return 1;
    if (CALL_CDECL(fn)) GAME_VAR(uint16_t, 0xa577fe) = (uint8_t)(GAME_VAR(uint8_t, 0xa577fe) + 1);
    return 0;
}
