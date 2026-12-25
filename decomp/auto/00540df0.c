#include "../decomp.h"

GAME_FN(0x540df0, CDECLCALL, uint32_t, SearchPaths_RegisterExit, (void)) {
    return CALL(Exit_Register, (void*)AT_SearchPaths_Destroy);
}
