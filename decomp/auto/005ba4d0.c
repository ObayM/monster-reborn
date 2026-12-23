#include "../decomp.h"

/* Selects an active encoding entry for the packet and dispatches the transformed packet. */
GAME_FN(0x5ba4d0, CDECLCALL, uint32_t, sub_5ba4d0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint16_t buf[10];
    uint32_t eax, ecx, edx, esi, g, i, count;
    uint32_t arr_low, arr_post, w0, w1, b;

    buf[0] = (uint16_t)param_1;

    edx = (param_1 >> 24) & 1;
    esi = (param_1 >> 21) & 3;
    edx = (edx << 2) | esi;
    esi = (param_1 >> 16) & 0x1f;
    edx = ((edx << 11) | esi) << 1;
    eax = (param_1 >> 31) & 1;
    edx |= eax;
    buf[1] = (uint16_t)edx;

    buf[2] = (uint16_t)((param_2 & 0xff) << 5);

    buf[3] = 0;
    buf[4] = 0;
    buf[5] = 0;
    buf[6] = 0;
    buf[7] = 0;
    buf[8] = 0;
    buf[9] = 0;

    g = GAME_VAR(uint32_t, 0xa55c94);
    if ((g & 0x7f00u) == 0) {
        if (CALL_CDECL(0x59dd90, buf, 0u, param_3) == 0)
            return 0;

        w1 = (uint32_t)buf[1];
        w0 = (uint32_t)buf[0];

        ecx = w1 & 0x3e;
        edx = w1 << 16;
        ecx |= edx;
        ecx <<= 5;
        edx = w1 & 0x4000;
        eax = w1 & 0x3000;
        ecx |= edx;
        ecx <<= 1;
        ecx |= eax;
        ecx <<= 9;
        ecx |= w0;

        return CALL_CDECL(0x5ba310, 0u, ecx, param_2, 0u);
    }

    i = 0;
    for (;;) {
        b = ((uint8_t *)0xa55c96)[i] & 0x3f;
        ecx = ((uint32_t)buf[1]) & 0xf03fu;
        arr_low = ((uint16_t *)0xa55ca8)[i * 2];
        buf[1] = (uint16_t)(ecx | (b << 6));

        arr_post = ((uint32_t *)0xa55ca8)[i];
        buf[8] = (uint16_t)arr_low;
        buf[9] = (uint16_t)(arr_post >> 16);

        if (CALL_CDECL(0x59dd90, buf, 0u, param_3) != 0) {
            w1 = (uint32_t)buf[1];
            arr_post = ((uint32_t *)0xa55ca8)[i];
            w0 = (uint32_t)buf[0];

            edx = w1 & 0xfc0;
            ecx = w1 << 12;
            edx |= ecx;
            edx <<= 4;
            ecx = w1 & 0x3e;
            edx |= ecx;
            edx <<= 5;
            ecx = w1 & 0x4000;
            eax = w1 & 0x3000;
            edx |= ecx;
            edx <<= 1;
            edx |= eax;
            edx <<= 9;
            edx |= w0;

            return CALL_CDECL(0x5ba310, 0u, edx, param_2, arr_post);
        }

        g = GAME_VAR(uint32_t, 0xa55c94);
        i++;
        count = (g >> 8) & 0x7f;
        if ((int32_t)i >= (int32_t)count)
            return 0;
    }
}
