#include "../decomp.h"

/* the C library's _exit: ends the program without cleaning up */
GAME_FN(0x5c7042, CDECLCALL, uint32_t, quick_exit_5c7042, (int code)) {
    return CALL_CDECL(0x5c7053, code, 1, 0);
}
