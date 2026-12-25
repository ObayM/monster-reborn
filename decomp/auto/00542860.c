#include "../decomp.h"

/* tail-calls a method on the global object at ArchiveCache_List */
GAME_FN(0x542860, CDECLCALL, uint32_t, ArchiveCache_Destroy, (void)) {
    return CALL(Vector_DestroyAll, &ArchiveCache_List);
}
