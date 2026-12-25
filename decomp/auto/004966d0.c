#include "../decomp.h"

/* clears the main app globals */
GAME_FN(0x4966d0, CDECLCALL, void, WinApp_ConstructMain, (void)) {
    WinApp_OwnsMain = 0;
    WinApp_OwnedMain = 0;
}
