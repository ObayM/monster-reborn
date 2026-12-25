#include "../decomp.h"

/* the C library: shows a fatal error and ends the program */
GAME_FN(0x5c5f60, CDECLCALL, uint32_t, Crt_FatalExit, (int message)) {
    if (GAME_VAR(int, ADDR(Crt_ErrorMode)) == 1) CALL(Crt_ErrorBanner);
    CALL(Runtime_ErrorReport, message);
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5f0ee0), 0xff);
}
