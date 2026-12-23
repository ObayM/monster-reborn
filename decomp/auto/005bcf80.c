#include "../decomp.h"

/* forwards a byte-pair config value to the parser at 0x5bcc70 with selector 10 */
GAME_FN(0x5bcf80, CDECLCALL, uint32_t, sub_5bcf80_5bcf80, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t v = (p2 & 0xff) | ((p3 & 0xff) << 8);
    return CALL_CDECL(0x5bcc70, p1, 10u, v, 0u);
}
