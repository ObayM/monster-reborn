#include "../decomp.h"

/* the C library: shows a fatal error and ends the program */
GAME_FN(0x5c5f60, CDECLCALL, uint32_t, amsg_exit_5c5f60, (int message)) {
    if (GAME_VAR(int, 0xa53928) == 1) CALL_CDECL(0x5ccc20);
    CALL_CDECL(0x5ccc59, message);
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5f0ee0), 0xff);
}
