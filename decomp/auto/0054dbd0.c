#include "../decomp.h"

/* registers a callback/object at 0x54dbe0 with the runtime at 0x5c387c */
GAME_FN(0x54dbd0, CDECLCALL, uint32_t, sub_54dbd0, (void)) {
    return CALL_CDECL(0x5c387c, (uint32_t)0x54dbe0);
}
