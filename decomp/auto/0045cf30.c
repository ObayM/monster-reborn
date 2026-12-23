#include "../decomp.h"

/* passes a function pointer to sub_5c387c (callback registration); returns its result */
GAME_FN(0x45cf30, CDECLCALL, uint32_t, sub_45cf30, (void)) {
    return CALL_CDECL(0x5c387c, (uint32_t)0x45cf40);
}
