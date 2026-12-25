#include "../decomp.h"

/* registers CardSortFile_Destroy with the C library's atexit */
GAME_FN(0x401e80, CDECLCALL, uint32_t, CardSortFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardSortFile_Destroy);
}
