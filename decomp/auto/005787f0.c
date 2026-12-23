#include "../decomp.h"

/* clamps a value, posts an event, updates a UI/state handler, then notifies a subsystem of the first argument */
GAME_FN(0x5787f0, CDECLCALL, void, sub_5787f0, (uint32_t param_1, uint32_t param_2)) {
    if (param_2 == 0) {
        return;
    }

    if ((int32_t)param_2 > 0xffff) {
        param_2 = 0xffff;
    }

    CALL_CDECL(0x5b9170,
               (param_1 != 0 ? 0x8000u : 0u) | 0x42u,
               param_2,
               0u,
               1u);

    CALL_CDECL(0x598590,
               (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u),
               0x11u,
               ((param_1 & 0xffffu) << 16) | (param_2 & 0xffffu));

    CALL_CDECL(0x59da10, param_1);
}
