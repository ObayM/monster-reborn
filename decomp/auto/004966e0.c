#include "../decomp.h"

/* calls FUN_005c387c (cdecl) passing the function pointer at 0x4966f0 as its only argument */
GAME_FN(0x4966e0, CDECLCALL, uint32_t, sub_4966e0, (void)) {
    return CALL_CDECL(0x5c387c, 0x4966f0);
}
