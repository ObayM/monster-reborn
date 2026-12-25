#include "../decomp.h"

/* thunk: calls the routine at Vector_Construct as thiscall on the global object at ArchiveCache_List */
GAME_FN(0x542840, CDECLCALL, uint32_t, ArchiveCache_Construct, (void)) {
    return CALL(Vector_Construct, &ArchiveCache_List);
}
