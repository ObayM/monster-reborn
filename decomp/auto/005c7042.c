#include "../decomp.h"

/* the C library's _exit: ends the program without cleaning up */
GAME_FN(0x5c7042, CDECLCALL, uint32_t, quick_exit, (int code)) {
    return CALL(CRT_doexit, code, 1, 0);
}
