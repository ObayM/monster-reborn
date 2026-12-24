#include "../decomp.h"

/* passes the address of a code label to a cdecl helper */
GAME_FN(0x494230, CDECLCALL, uint32_t, sub_494230, (void)) {
    return CALL_CDECL(0x5c387c, (uint32_t)0x494240);
}
