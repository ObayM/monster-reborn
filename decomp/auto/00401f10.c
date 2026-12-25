#include "../decomp.h"

/* tail-calls GameFile_Destruct with this = DialogText_File */
GAME_FN(0x401f10, CDECLCALL, uint32_t, DialogTextFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &DialogText_File);
}
