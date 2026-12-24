#include "../decomp.h"

/* registers a callback (at 0x558b30) with the routine at 0x5c387c */
GAME_FN(0x558b20, CDECLCALL, uint32_t, sub_558b20, (void)) {
    return CALL_CDECL(0x5c387c, 0x558b30);
}
