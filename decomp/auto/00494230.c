#include "../decomp.h"

/* passes the address of a code label to a cdecl helper */
GAME_FN(0x494230, CDECLCALL, uint32_t, ThreadTable_RegisterLockExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ThreadTable_DestructLock);
}
