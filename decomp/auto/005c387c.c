#include "../decomp.h"

/* The C library's atexit. */
GAME_FN(0x5c387c, CDECLCALL, int, Exit_Register, (uint32_t function)) {
    uint32_t ok = CALL(Exit_AddFunction, function);
    return ok ? 0 : -1;
}
