#include "../decomp.h"

/* Copies the shared list of search directories. */
GAME_FN(0x542140, CDECLCALL, uint32_t *, GameFile_GetSearchPaths, (uint32_t *node)) {
    uint32_t zero = 0;

    node[0] = ADDR(SharedRef_StringListVtable);
    if (GameFile_SearchPathsNext != zero) {
        node[2] = ADDR(GameFile_SearchPaths);
        node[3] = GameFile_SearchPathsPrev;
        *(uint32_t *)(GameFile_SearchPathsPrev + 8) = (uint32_t)node;
        node[1] = GameFile_SearchPathList;
        GameFile_SearchPathsPrev = (uint32_t)node;
    } else {
        node[2] = zero;
        node[3] = zero;
        node[1] = GameFile_SearchPathList;
    }
    return node;
}
