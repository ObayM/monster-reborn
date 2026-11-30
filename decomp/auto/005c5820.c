#include "../decomp.h"

/* locks around a stream operation (CRT-style lock/unlock wrapper) */
GAME_FN(0x5c5820, CDECLCALL, uint32_t, sub_5c5820, (uint32_t arg)) {
    uint32_t r;
    CALL_CDECL(0x5cae9b, arg);
    r = CALL_CDECL(0x5c5842, arg);
    CALL_CDECL(0x5caeed, arg);
    return r;
}
