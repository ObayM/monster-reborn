#include "../decomp.h"

/* Checks a movement/command result against a signed range and applies the corresponding direction change. */
GAME_FN(0x468640, THISCALL, uint32_t, sub_468640, (void *self, uint32_t param_2, uint32_t param_3, uint32_t *param_4)) {
    uint32_t sub;
    uint32_t esi;
    uint32_t eax;
    int32_t sx;

    CALL_THIS(0x4679b0, self, param_2, param_3);

    if (FIELD(uint32_t, self, 0x8ec) != 1 || param_2 == 3) {
        return 0;
    }

    esi = (param_2 != 0 ? 1u : 0xffffffffu) * param_3;
    sub = FIELD(uint32_t, self, 0xa5c);
    eax = FIELD(uint32_t, (void *)sub, 0x9c) + esi;
    sx = (int32_t)eax;

    if (sx <= 15 && sx >= -15) {
        if ((int32_t)esi > 0) {
            CALL_THIS(0x476d20, sub, param_3);
        } else if ((int32_t)esi < 0) {
            CALL_THIS(0x476db0, sub, param_3);
        }
        return 1;
    }

    CALL_THIS(0x4757c0, GAME_VAR(uint32_t, 0x5f337c), 6, 400, 300);
    *param_4 = 1;
    return 0;
}
