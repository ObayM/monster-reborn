#include "../decomp.h"

/* atexit-style cleanup of the path globals, done only once */
GAME_FN(0x540e00, CDECLCALL, void, SearchPaths_Destroy, (void)) {
    uint8_t flags = Path_ExitGuards;
    if ((flags & 2) == 0) {
        Path_ExitGuards = (uint8_t)(flags | 2);
        CALL(SharedRef_DestructStringList, ADDR(GameFile_SearchPaths));
    }
}
