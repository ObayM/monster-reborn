#include "../decomp.h"

/* registers a callback (function at 0x565290) with the routine at 0x5c387c */
GAME_FN(0x565280, CDECLCALL, uint32_t, sub_565280, (void)) {
    return CALL_CDECL(0x5c387c, (void *)0x565290);
}
