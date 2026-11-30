#include "../decomp.h"

/* checks that a game object can be handled for the number of steps its type needs; 0 if any step fails */
GAME_FN(0x5aee70, CDECLCALL, uint32_t, sub_5aee70_5aee70, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t t = CALL_CDECL(0x4026c0, param_2) & 0xffff;
    int32_t count;
    int32_t idx;
    int32_t r;
    if (t > 6) {
        count = 2;
    } else if (t <= 4) {
        count = 0;
    } else {
        count = 1;
    }
    r = -1;
    idx = 0;
    if (count > 0) {
        do {
            r = (int32_t)CALL_CDECL(0x5aece0, param_1, (uint32_t)r, param_2 & 0xffff, (uint32_t)(param_3 == 0));
            if (r == -1) {
                return 0;
            }
            idx++;
        } while (idx < count);
    }
    return 1;
}
