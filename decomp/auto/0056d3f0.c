#include "../decomp.h"

/* returns 1 if any of several condition checks (for side param) is positive */
GAME_FN(0x56d3f0, CDECLCALL, uint32_t, sub_56d3f0, (uint32_t param_1)) {
    int32_t r;
    r = (int32_t)CALL(Field_CountActive, 1 - param_1, 0x445);
    if (r > 0) {
        return 1;
    }
    r = (int32_t)CALL(Field_CountActiveBoth, 0x461);
    if (r > 0) {
        return 1;
    }
    if (param_1 == (GAME_VAR(uint8_t, Duel_Phase) & 1)) {
        r = (int32_t)CALL(Field_CountActiveBoth, 0x480);
        if (r > 0) {
            return 1;
        }
    }
    return 0;
}
