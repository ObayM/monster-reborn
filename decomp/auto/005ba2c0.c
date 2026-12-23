#include "../decomp.h"

/* returns true when the function at 0x41f570 reports zero */
GAME_FN(0x5ba2c0, CDECLCALL, uint32_t, sub_5ba2c0, (void)) {
    uint32_t r = CALL_CDECL(0x41f570);
    return (r == 0) ? 1 : 0;
}
