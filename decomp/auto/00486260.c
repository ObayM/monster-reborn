#include "../decomp.h"

/* sets a one-time flag and registers the handler at 0x4481f0 */
GAME_FN(0x486260, CDECLCALL, uint32_t, sub_486260, (void)) {
    uint8_t *p = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*p & 1) == 0) {
        *p |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
