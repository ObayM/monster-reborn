#include "../decomp.h"

/* sets a one-time flag and registers a callback */
GAME_FN(0x480970, CDECLCALL, uint32_t, sub_480970, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, 0xA585A8);
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL_CDECL(0x5C387C, 0x4481F0);
}
