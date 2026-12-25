#include "../decomp.h"

/* thunk: tail-calls the method at GameFile_Construct with this = the global object at CardDesc_File */
GAME_FN(0x401e30, CDECLCALL, uint32_t, CardDescFile_Construct, (void)) {
    return CALL(GameFile_Construct, (void *)0x5f2548);
}
