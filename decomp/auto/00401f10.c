#include "../decomp.h"

/* thunk: invokes function GameFile_Destruct (thiscall) on the global object at DialogText_File */
GAME_FN(0x401f10, CDECLCALL, uint32_t, DialogTextFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, (void *)0x5f24b8);
}
