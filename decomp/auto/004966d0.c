#include "../decomp.h"

/* clears a pair of global state variables (byte flag and dword counter) */
GAME_FN(0x4966d0, CDECLCALL, void, ClearGlobalState_4966d0, (void))
{
    GAME_VAR(uint8_t, 0x5f3528) = 0;
    GAME_VAR(uint32_t, 0x5f352c) = 0;
}
