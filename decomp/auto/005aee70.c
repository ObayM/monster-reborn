#include "../decomp.h"

GAME_FN(0x5aee70, CDECLCALL, uint32_t, Cpu_HasTributesFor, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t t = CALL(Card_Level, param_2) & 0xffff;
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
            r = (int32_t)CALL(Cpu_PickTributeFor, param_1, (uint32_t)r, param_2 & 0xffff, (uint32_t)(param_3 == 0));
            if (r == -1) {
                return 0;
            }
            idx++;
        } while (idx < count);
    }
    return 1;
}
