#include "../decomp.h"

/* thunk: invokes the thiscall routine at Vector_Construct on the global object at ThreadTable_Entries */
GAME_FN(0x494180, CDECLCALL, uint32_t, ThreadTable_ConstructEntries, (void)) {
    return CALL(Vector_Construct, (void *)0x5f34c8);
}
