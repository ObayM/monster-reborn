#include "../decomp.h"

/* checks a unit's flags and mode byte, issuing a state change and returning the new mode */
GAME_FN(0x589b10, CDECLCALL, uint32_t, sub_589b10, (uint8_t *param_1)) {
    uint32_t bVar1 = (uint32_t)(param_1[6] & 1);
    uint32_t g;
    uint32_t r;

    if ((param_1[4] & 4) != 0) {
        return 0;
    }
    g = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);
    if (g == 0x7f) {
        r = CALL_CDECL(0x5bcdc0, bVar1, 1, 0, 1);
        return (r & 0xffff0000u) | 0x7e;
    }
    if (g == 0x80) {
        r = CALL_CDECL(0x5bce50, bVar1, 1, 1);
        return (r & 0xffff0000u) | 0x7f;
    }
    return 0;
}
