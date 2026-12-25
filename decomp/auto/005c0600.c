#include "../decomp.h"

/* resets something and returns 1; clears a global byte flag */
GAME_FN(0x5c0600, CDECLCALL, unsigned char, Sfx_Shutdown, (void)) {
    CALL(Sfx_FreeAll);
    GAME_VAR(unsigned char, ADDR(Sfx_IsReady)) = 0;
    return 1;
}
