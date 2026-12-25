#include "../decomp.h"

GAME_FN(0x540dd0, CDECLCALL, uint32_t, SearchPaths_StaticInit, (void)) {
    CALL(SearchPaths_Construct);
    return CALL(SearchPaths_RegisterExit);
}
