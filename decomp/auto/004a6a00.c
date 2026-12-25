#include "../decomp.h"

/* passes a callback (LAB_004a6a10) to the registrar at Exit_Register */
GAME_FN(0x4a6a00, CDECLCALL, uint32_t, DirectSound_RegisterHolderExit, (void)) {
    return CALL(Exit_Register, AT_DirectSound_DestructHolder);
}
