#include "../decomp.h"

/* registers the static destructor with the C library's atexit */
GAME_FN(0x55ddb0, CDECLCALL, uint32_t, SoundSet_AtExit, (void)) {
    return CALL(Exit_Register, AT_SoundSet_StaticDestruct);
}
