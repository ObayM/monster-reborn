#include "../decomp.h"

static uint32_t Value_589610(uint8_t *p) {
    return *(volatile uint16_t *)(p + 0);
}

static uint32_t FlagBit_589610(uint8_t *p) {
    return (uint32_t)(*(volatile uint8_t *)(p + 2) & 1u);
}

static int CheckCond_589610(uint8_t *p) {
    uint8_t al = GAME_VAR(volatile uint8_t, 0xa54e5c);
    uint32_t ax;

    al >>= 1;
    ax = (uint32_t)al & 3u;
    if (FlagBit_589610(p) != 0)
        ax >>= 1;
    return (((uint8_t)(~ax)) & 1u) != 0;
}

/* dispatches a state-driven command according to the packed flags and current mode */
GAME_FN(0x589610, CDECLCALL, uint16_t, sub_589610, (uint8_t *p)) {
    uint16_t flags = *(volatile uint16_t *)(p + 2);
    uint32_t t;
    uint32_t u;

    if ((flags & 0x3000) != 0x2000) {
        CALL_CDECL(0x579790, (uint32_t)(flags & 1), Value_589610(p), 3);
        if (CheckCond_589610(p))
            CALL_CDECL(0x5bf800, 0xa2);
        return 0;
    }

    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x7c:
        t = ((uint32_t)flags << 15) | 0x60;
        CALL_CDECL(0x5b9170, t, 0, 0, 0);
        return 0;

    case 0x7e:
        t = CALL_CDECL(0x40cab0);
        CALL_CDECL(0x5adb10, FlagBit_589610(p), t, 1, 0, 0xd, (uint32_t)(flags & 1));
        return 0x7d;

    case 0x7f:
        t = CALL_CDECL(0x4022e0, Value_589610(p)) & 0xffff;
        CALL_CDECL(0x40c940, FlagBit_589610(p), 6, t, 0);
        return 0x7e;

    case 0x80:
        t = CALL_CDECL(0x570b40, (uint32_t)(flags & 1));
        if (t != 0) {
            t = CALL_CDECL(0x56a000, FlagBit_589610(p));
            if (t != 0) {
                u = CALL_CDECL(0x4022e0, Value_589610(p));
                t = CALL_CDECL(0x599e30, FlagBit_589610(p), u, 0);
                if (t != 0) {
                    u = CALL_CDECL(0x4022e0, (t & 0xffff0000u) | Value_589610(p)) & 0xffff;
                    CALL_CDECL(0x5797c0, FlagBit_589610(p), u, 0);
                    if (CheckCond_589610(p))
                        CALL_CDECL(0x5bf800, 0x30);
                    return 0x7f;
                }
            }
        }
        return 0;

    default:
        return 0;
    }
}
