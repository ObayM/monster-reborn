#include "../decomp.h"

/* The C library's atexit. */
GAME_FN(0x5c387c, CDECLCALL, int, Exit_Register, (uint32_t param_1)) {
    uint32_t r = CALL(Exit_AddFunction, param_1);
    return (r != 0) ? 0 : -1;
}
