#include "../decomp.h"

/* scans two groups of five board slots for active flagged cards and posts event 0x52a when any qualify */
GAME_FN(0x5a4560, CDECLCALL, uint32_t, Board_ScanActivated_5a4560, (uint32_t param_1)) {
    uint32_t accum;
    uint32_t outer;
    uint32_t bitBase;
    int i;

    if ((GAME_VAR(uint32_t, 0xa57800) & 0x7f00) != 0)
        return 1;
    if (CALL_CDECL(0x5699c0, 0x52a) == 0)
        return 1;

    accum = 0;
    for (outer = 0, bitBase = 0; bitBase < 0x20; outer++, bitBase += 0x10) {
        uint8_t *p = (uint8_t *)0xa55d74 + (outer & 1) * 0xd44;
        for (i = 0; i < 5; i++, p += 0x90) {
            uint32_t raw;
            uint16_t r;
            if ((*(uint32_t *)p & 0xfff) == 0)
                continue;
            if ((p[6] & 2) == 0)
                continue;
            raw = (uint32_t)*(uint16_t *)p & 0xfff;
            r = (uint16_t)CALL_CDECL(0x4026c0, raw);
            if (r > 3)
                continue;
            if ((*(uint32_t *)(p + 0x8c) & 0x10000) == 0)
                continue;
            accum |= 1u << (((uint32_t)i + bitBase) & 31u);
        }
    }
    if (accum == 0)
        return 1;

    {
        uint32_t esi = 1 - param_1;
        uint32_t eventArg;
        uint32_t id;
        uint32_t d, cx;

        if (CALL_CDECL(0x5699a0, esi, 0x52a) == 0)
            esi = param_1;
        eventArg = (esi != 0) ? 0x801e : 0x1e;
        CALL_CDECL(0x5b9170, eventArg, 0x52a, 1, 0);
        id = CALL_CDECL(0x402460, 0x52a) & 0xffff;
        /* accum was left on the stack by the previous call's push pair and is the third argument here */
        CALL_CDECL(0x5777f0, esi, id, accum);
        d = GAME_VAR(uint32_t, 0xa57800);
        cx = (((d & 0xff00) + 0x100) ^ d) & 0x7f00;
        GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)cx;
    }
    return 0;
}
