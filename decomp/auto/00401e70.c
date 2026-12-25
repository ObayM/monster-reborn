#include "../decomp.h"

/* tail-thunk: runs the method at GameFile_Construct with the global object at CardSort_File as `this` */
GAME_FN(0x401e70, CDECLCALL, uint32_t, CardSortFile_Construct, (void)) {
    return CALL(GameFile_Construct, (void *)0x5f2518);
}
