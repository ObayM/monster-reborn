#include "../decomp.h"

/* registers a callback (address 0x401f10) with a runtime helper */
GAME_FN(0x401f00, CDECLCALL, uint32_t, sub_401f00, (void)) {
    return CALL_CDECL(0x5c387c, 0x401f10);
}
