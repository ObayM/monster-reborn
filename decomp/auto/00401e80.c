#include "../decomp.h"

/* thunk: registers the routine at CardSortFile_Destroy with the CRT (likely _atexit) */
GAME_FN(0x401e80, CDECLCALL, uint32_t, CardSortFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardSortFile_Destroy);
}
