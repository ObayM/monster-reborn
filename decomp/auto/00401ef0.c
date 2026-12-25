#include "../decomp.h"

/* thunk: forwards to the thiscall method at GameFile_Construct with a fixed global object as `this` */
GAME_FN(0x401ef0, CDECLCALL, uint32_t, DialogTextFile_Construct, (void)) {
    return CALL(GameFile_Construct, (void *)0x5f24b8);
}
