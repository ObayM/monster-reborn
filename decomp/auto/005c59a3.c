#include "../decomp.h"

/* CRT-style wrapper: lock (param_4), call the worker with 4 args, then unlock */
GAME_FN(0x5c59a3, CDECLCALL, uint32_t, sub_5c59a3, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint32_t r;
    CALL(CRT_LockFile, d);
    r = CALL(fread_5c59d2, a, b, c, d);
    CALL(CRT_UnlockFile, d);
    return r;
}
