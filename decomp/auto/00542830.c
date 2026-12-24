#include "../decomp.h"

/* runs 0x542840, then tail-calls 0x542850 */
GAME_FN(0x542830, CDECLCALL, uint32_t, sub_542830, (void)) {
    CALL_CDECL(0x542840);
    return CALL_CDECL(0x542850);
}
