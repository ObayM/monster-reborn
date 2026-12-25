#include "../decomp.h"

/* registers the cleanup routine with the exit registrar */
GAME_FN(0x4a6a00, CDECLCALL, uint32_t, DirectSound_RegisterHolderExit, (void)) {
    return CALL(Exit_Register, AT_DirectSound_DestructHolder);
}
