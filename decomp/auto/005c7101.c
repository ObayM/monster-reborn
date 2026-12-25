#include "../decomp.h"

/* lets go of the CRT lock that guards the exit handler list */
GAME_FN(0x5c7101, CDECLCALL, uint32_t, Crt_UnlockExit, (void)) {
    return CALL(Crt_Unlock, 0xd);
}
