#include "../decomp.h"

/* forwards to 0x576960 with fixed arguments 0xe and 2 */
GAME_FN(0x576940, CDECLCALL, uint32_t, sub_576940_576940, (uint16_t *p1, uint32_t p2)) {
    return CALL_CDECL(0x576960, p1, p2, 0xe, 2);
}
