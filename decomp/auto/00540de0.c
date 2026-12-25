#include "../decomp.h"

GAME_FN(0x540de0, CDECLCALL, uint32_t, SearchPaths_Construct, (void)) {
    return CALL(SharedRef_InitStringList, &GameFile_SearchPaths, 0, 0);
}
