#include "../decomp.h"

/* sets a one-time flag and registers a callback */
GAME_FN(0x480970, CDECLCALL, uint32_t, sub_480970, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, StaticInit_Guard);
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(sub_5c387c, 0x4481F0);
}
