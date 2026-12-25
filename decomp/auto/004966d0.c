#include "../decomp.h"

/* clears a pair of global state variables (byte flag and dword counter) */
GAME_FN(0x4966d0, CDECLCALL, void, WinApp_ConstructMain, (void))
{
    WinApp_OwnsMain = 0;
    WinApp_OwnedMain = 0;
}
