#include "../decomp.h"

/* calls FUN_005c387c with the address of a local label/callback and cleans the stack */
GAME_FN(0x558b80, CDECLCALL, uint32_t, WipeNoise_AtExit, (void)) {
    return CALL(Exit_Register, AT_WipeNoise_StaticDestruct);
}
