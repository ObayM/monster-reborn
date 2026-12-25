#include "../decomp.h"

/* invokes a two-argument method on the global object at GameFile_SearchPaths */
GAME_FN(0x540de0, CDECLCALL, uint32_t, SearchPaths_Construct, (void)) {
    return CALL(SharedRef_InitStringList, (void *)0x5f6dc0, 0, 0);
}
