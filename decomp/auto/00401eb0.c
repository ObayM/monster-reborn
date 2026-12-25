#include "../decomp.h"

/* thunk: tail-calls GameFile_Construct with `this` = DialogIndex_File */
GAME_FN(0x401eb0, CDECLCALL, uint32_t, DialogIndexFile_Construct, (void)) {
    return CALL(GameFile_Construct, (void *)0x5f24e8);
}
