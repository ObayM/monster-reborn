#include "../decomp.h"

/* runs two initialization/cleanup routines in sequence */
GAME_FN(0x4a69e0, CDECLCALL, uint32_t, DirectSound_StaticInitHolder, (void)) {
    CALL(DirectSound_ConstructHolder);
    return CALL(DirectSound_RegisterHolderExit);
}
