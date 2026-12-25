#include "../decomp.h"

/* registers the table's destructor with the C library's atexit */
GAME_FN(0x494190, CDECLCALL, uint32_t, ThreadTable_RegisterEntriesExit, (void)) {
    return CALL(Exit_Register, AT_ThreadTable_DestructEntries);
}
