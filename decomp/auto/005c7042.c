#include "../decomp.h"

/* the C library's _exit: ends the program without cleaning up */
GAME_FN(0x5c7042, CDECLCALL, uint32_t, Crt_QuickExit, (int code)) {
    return CALL(Crt_DoExit, code, 1, 0);
}
