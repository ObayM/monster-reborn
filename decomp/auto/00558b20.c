#include "../decomp.h"

/* registers WipeCosines_StaticDestruct with the C library's atexit */
GAME_FN(0x558b20, CDECLCALL, uint32_t, WipeCosines_AtExit, (void)) {
    return CALL(Exit_Register, AT_WipeCosines_StaticDestruct);
}
