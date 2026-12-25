#include "../types/std.h"

/* Links a new shared string list into the ring of search directories and returns it. */
GAME_FN(0x542140, CDECLCALL, uint32_t *, GameFile_GetSearchPaths, (SharedRef *node)) {
    node->vtbl = ADDR(StringListRef_Vtable);
    if (GameFile_SearchPathsNext != 0) {
        node->next = (SharedRef *)&GameFile_SearchPaths;
        SharedRef *prev = (SharedRef *)GameFile_SearchPathsPrev;
        node->prev = prev;
        prev->next = node;
        node->obj = (void *)GameFile_SearchPathList;
        GameFile_SearchPathsPrev = (uint32_t)node;
    } else {
        node->next = NULL;
        node->prev = NULL;
        node->obj = (void *)GameFile_SearchPathList;
    }
    return (uint32_t *)node;
}
