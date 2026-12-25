#include "../decomp.h"

GAME_FN(0x494170, CDECLCALL, uint32_t, ThreadTable_StaticInitEntries, (void)) {
    CALL(ThreadTable_ConstructEntries);
    return CALL(ThreadTable_RegisterEntriesExit);
}
