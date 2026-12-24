#include "../decomp.h"

/* checks a unit's type bits against a table and counts matches among 2x5 sub-slots */
GAME_FN(0x57f810, CDECLCALL, uint32_t, sub_57f810_57f810,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint8_t cl;
    uint16_t ax;
    uint32_t u0, u1;
    uint32_t count = 0;
    uint32_t *slot;

    if (param_3 != 0) return 0;

    cl = GAME_VAR(uint8_t, 0xa577fa);
    ax = *(uint16_t *)((uint8_t *)param_1 + 2);
    if ((((uint8_t)(ax & 0xff) ^ cl) & 1) != 0) return 0;
    if ((cl & 0xe) != 2) return 0;

    u0 = (uint32_t)ax & 1;
    u1 = ((uint32_t)ax >> 1) & 0x1f;
    if ((*(uint8_t *)((uint32_t)0xa55d7a + u0 * 0xd44u + u1 * 0x90u) & 2) == 0) return 0;

    if (CALL_CDECL(0x56a140, u0, u0, u1) == 0) return 0;

    slot = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    *slot = 0;
    for (;;) {
        uint32_t outer = *slot & 0xff;
        uint32_t ebx;
        for (ebx = 0; ebx < 5; ebx++) {
            uint32_t arg = ((ebx & 0xff) << 8) | outer;
            if (CALL_CDECL(0x57a630, param_1, arg) != 0) {
                count++;
                if (count > 1) return 1;
            }
        }
        {
            uint32_t n = *slot + 1;
            *slot = n;
            if ((int32_t)n >= 2) return 0;
        }
    }
}
