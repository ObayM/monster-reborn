#include "../decomp.h"

/* resets something and returns 1; clears a global byte flag */
GAME_FN(0x5c0600, CDECLCALL, unsigned char, sub_5c0600, (void)) {
    CALL_CDECL(0x5c0e00);
    GAME_VAR(unsigned char, 0xa53898) = 0;
    return 1;
}
