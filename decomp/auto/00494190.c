#include "../decomp.h"

/* passes a callback address to FUN_005c387c (likely an atexit/registration helper) */
GAME_FN(0x494190, CDECLCALL, void, sub_494190, (void)) {
    CALL_CDECL(0x5c387c, (uint32_t)0x4941a0);
}
