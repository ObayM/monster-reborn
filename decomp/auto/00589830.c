#include "../decomp.h"

GAME_FN(0x589830, CDECLCALL, uint32_t, Run_HeavyStorm, (uint8_t *p)) {
    uint32_t ret;

    if ((p[4] & 4) != 0) {
        return ((uint32_t)p) & 0xffff0000u;
    }
    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80) {
        return ((uint32_t)p) & 0xffff0000u;
    }
    ret = CALL(Field_DestroyBy, p, 0x7e007e0);
    return (ret & 0xffff0000u) | 0x7fu;
}
