#include "../decomp.h"

/* forwards a pointer to LAB_0055ddc0 to FUN_005c387c (cdecl, one arg) */
GAME_FN(0x55ddb0, CDECLCALL, uint32_t, SoundSet_AtExit, (void)) {
    return CALL(Exit_Register, AT_SoundSet_StaticDestruct);
}
