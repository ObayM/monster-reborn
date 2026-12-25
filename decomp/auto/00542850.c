#include "../decomp.h"

/* registers a callback at ArchiveCache_Destroy with the handler at Exit_Register */
GAME_FN(0x542850, CDECLCALL, uint32_t, ArchiveCache_RegisterExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ArchiveCache_Destroy);
}
