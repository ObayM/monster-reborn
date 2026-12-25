#include "../decomp.h"

/* releases every loaded sound and marks the module not ready */
GAME_FN(0x5c0600, CDECLCALL, unsigned char, Sfx_Shutdown, (void)) {
    CALL(Sfx_FreeAll);
    Sfx_IsReady = 0;
    return 1;
}
