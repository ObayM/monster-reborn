#include "../decomp.h"

/* thunk: runs the thiscall Vector_Construct on the global thread table */
GAME_FN(0x494180, CDECLCALL, uint32_t, ThreadTable_ConstructEntries, (void)) {
    return CALL(Vector_Construct, &ThreadTable_Entries);
}
