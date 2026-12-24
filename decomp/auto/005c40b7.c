#include "../decomp.h"

/* time()-like: gets local/system time, caches DST flag keyed on system time, returns FUN_005c7823(local fields, dst) via *out */
GAME_FN(0x5c40b7, CDECLCALL, uint32_t, Time_GetLocal_5c40b7, (uint32_t *out)) {
    uint16_t loc[8];
    uint16_t sys[8];
    uint8_t tz[172];
    uint32_t dst;
    uint32_t r;

    CALL_STD(GAME_VAR(uint32_t, 0x5da170), loc);
    CALL_STD(GAME_VAR(uint32_t, 0x5da174), sys);

    if (sys[5] == GAME_VAR(uint16_t, 0xa5390a) &&
        sys[4] == GAME_VAR(uint16_t, 0xa53908) &&
        sys[3] == GAME_VAR(uint16_t, 0xa53906) &&
        sys[1] == GAME_VAR(uint16_t, 0xa53902) &&
        sys[0] == GAME_VAR(uint16_t, 0xa53900)) {
        dst = GAME_VAR(uint32_t, 0xa538f8);
    } else {
        uint32_t t = CALL_STD(GAME_VAR(uint32_t, 0x5da178), tz);
        if (t == 0xffffffff) {
            dst = 0xffffffff;
        } else if (t == 2 && FIELD(uint16_t, tz, 0x9a) != 0 && FIELD(uint32_t, tz, 0xa8) != 0) {
            dst = 1;
        } else {
            dst = 0;
        }
        GAME_VAR(uint32_t, 0xa53900) = ((uint32_t *)sys)[0];
        GAME_VAR(uint32_t, 0xa53904) = ((uint32_t *)sys)[1];
        GAME_VAR(uint32_t, 0xa53908) = ((uint32_t *)sys)[2];
        GAME_VAR(uint32_t, 0xa5390c) = ((uint32_t *)sys)[3];
        GAME_VAR(uint32_t, 0xa538f8) = dst;
    }

    r = CALL_CDECL(0x5c7823, (uint32_t)loc[0], (uint32_t)loc[1], (uint32_t)loc[3],
                   (uint32_t)loc[4], (uint32_t)loc[5], (uint32_t)loc[6], dst);
    if (out) {
        *out = r;
    }
    return r;
}
