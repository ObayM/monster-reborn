#include "../decomp.h"

/* runs a one-time initialization when bit 2 of a global flag is clear */
GAME_FN(0x540e00, CDECLCALL, void, SearchPaths_Destroy, (void)) {
    uint8_t flags = Path_ExitGuards;
    if ((flags & 2) == 0) {
        Path_ExitGuards = (uint8_t)(flags | 2);
        CALL(SharedRef_DestructStringList, 0x5f6dc0);
    }
}
