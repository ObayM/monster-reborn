#include "../decomp.h"

/* checks a record's timestamp against the configured range and runs two setup calls with level/config data */

static void Call5ca02a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
                       uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9,
                       uint32_t a10) {
    CALL(Calendar_SetTime, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

GAME_FN(0x5c9e7e, CDECLCALL, uint32_t, Time_CheckDstRange, (uint8_t *param_1)) {
    uint32_t p5;
    int32_t lo, hi, cur;

    if (GAME_VAR(uint32_t, ADDR(Time_UsesDaylight)) == 0)
        return 0;

    p5 = FIELD(uint32_t, param_1, 0x14);
    if (p5 != GAME_VAR(uint32_t, ADDR(Time_DstStartYear)) || p5 != GAME_VAR(uint32_t, ADDR(Time_DstEndYear))) {
        if (GAME_VAR(uint32_t, ADDR(Time_UsesSystemZone)) == 0) {
            Call5ca02a(1u, 1u, p5, 4u, 1u, 0u, 0u, 2u, 0u, 0u, 0u);
            Call5ca02a(0u, 1u, FIELD(uint32_t, param_1, 0x14), 10u, 5u, 0u, 0u, 2u, 0u, 0u, 0u);
        } else {
            if (GAME_VAR(uint16_t, 0xa53b00) == 0) {
                Call5ca02a(1u, 1u, p5,
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b02),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b06),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b04),
                           0u,
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b08),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b0a),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b0c),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b0e));
            } else {
                Call5ca02a(1u, 0u, p5,
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b02),
                           0u, 0u,
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b06),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b08),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b0a),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b0c),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53b0e));
            }
            if (GAME_VAR(uint16_t, 0xa53aac) == 0) {
                Call5ca02a(0u, 1u, FIELD(uint32_t, param_1, 0x14),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53aae),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab2),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab0),
                           0u,
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab4),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab6),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab8),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53aba));
            } else {
                Call5ca02a(0u, 0u, FIELD(uint32_t, param_1, 0x14),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53aae),
                           0u, 0u,
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab2),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab4),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab6),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53ab8),
                           (uint32_t)GAME_VAR(uint16_t, 0xa53aba));
            }
        }
    }

    lo = Time_DstStartDay;
    hi = Time_DstEndDay;
    cur = FIELD(int32_t, param_1, 0x1c);

    if (lo < hi) {
        if (cur < lo || cur > hi)
            return 0;
        if (cur > lo && cur < hi)
            return 1;
    } else {
        if (cur < hi || cur > lo)
            return 1;
        if (cur > hi && cur < lo)
            return 0;
    }

    {
        uint32_t t = FIELD(uint32_t, param_1, 0x08);
        t = t * 60u;
        t += FIELD(uint32_t, param_1, 0x04);
        t = t * 60u;
        t += FIELD(uint32_t, param_1, 0x00);
        t = t * 1000u;
        if (cur == lo)
            return ((int32_t)t >= Time_DstStartMs) ? 1u : 0u;
        return ((int32_t)t < GAME_VAR(int32_t, ADDR(Time_DstEndMs))) ? 1u : 0u;
    }
}
