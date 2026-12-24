#include "../decomp.h"

/* checks p1/p2 via 0x439ef0; on failure records an error with 0x439d80 and returns 0 */
GAME_FN(0x439ff0, THISCALL, uint32_t, sub_439ff0, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r = CALL_THIS(0x439ef0, self, p1, p2);
    if (r == 0) {
        CALL_THIS(0x439d80, self, p1 + 4, p2, p3, 0x35, 0x12b);
        r = 0;
    }
    return r;
}
