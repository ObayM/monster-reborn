#include "../decomp.h"

/* thunk: tail-calls GameFile_Construct with this = DialogText_File */
GAME_FN(0x401ef0, CDECLCALL, uint32_t, DialogTextFile_Construct, (void)) {
    return CALL(GameFile_Construct, &DialogText_File);
}
