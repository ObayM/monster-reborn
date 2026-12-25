#include "../decomp.h"

/* passes a callback address to FUN_005c387c (likely an atexit/registration helper) */
GAME_FN(0x494190, CDECLCALL, uint32_t, ThreadTable_RegisterEntriesExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ThreadTable_DestructEntries);
}
