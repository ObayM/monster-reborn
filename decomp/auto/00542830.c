#include "../decomp.h"

/* runs ArchiveCache_Construct, then tail-calls ArchiveCache_RegisterExit */
GAME_FN(0x542830, CDECLCALL, uint32_t, ArchiveCache_StaticInit, (void)) {
    CALL(ArchiveCache_Construct);
    return CALL(ArchiveCache_RegisterExit);
}
