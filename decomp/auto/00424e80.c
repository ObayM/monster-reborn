#include "../decomp.h"

/* builds a four-word span descriptor and issues draw commands through two objects */
GAME_FN(0x424e80, CDECLCALL, uint32_t, Status_DrawGradientSpan,
        (uint32_t param1, uint32_t param2, int32_t param3, uint32_t param4, int32_t param5))
{
    uint32_t frame[6];
    int32_t orig5, c, quarter, y, z, yreg, edi, limit, divq, quotient;
    uint32_t v, ebx, esi, base, eax_y, prod, f0, val;

    if (param5 <= 0)
        return 0;

    orig5 = param5;

    CALL_THIS(*(uint32_t *)(*(uint32_t *)param2 + 0x38), param2,
              (uint32_t)&param5, (uint32_t)&frame[0]);

    c = param5;
    quarter = c / 4;
    prod = ((uint32_t)quarter + (uint32_t)c) * (uint32_t)orig5;
    y = (int32_t)prod >> 8;
    frame[1] = (uint32_t)y;
    z = (int32_t)((uint32_t)y - (uint32_t)quarter);

    if (z > 0) {
        frame[2] = 0;
        frame[3] = 0;
        frame[4] = (c < z) ? (uint32_t)c : (uint32_t)z;
        frame[5] = frame[0];

        CALL_THIS(*(uint32_t *)(*(uint32_t *)param1 + 0x08), param1,
                  param2, (uint32_t)param3, param4,
                  (uint32_t)&frame[2], 0, 0);

        c = param5;
    }

    v = (z < 0) ? 0u : (uint32_t)z;
    edi = (int32_t)v;
    ebx = (uint32_t)edi + (uint32_t)param3;
    eax_y = (uint32_t)y - (uint32_t)edi;
    esi = (eax_y << 8) - eax_y;
    base = 1u - (uint32_t)param3;

    yreg = y;
    for (;;) {
        limit = (c < yreg) ? c : yreg;
        if (edi >= limit)
            break;

        f0 = frame[0];
        val = base + ebx;
        frame[4] = val;
        frame[5] = f0;
        frame[2] = (uint32_t)edi;
        frame[3] = 0;

        divq = c / 4;
        quotient = (int32_t)esi / divq;

        CALL_THIS(*(uint32_t *)(*(uint32_t *)param1 + 0x10), param1,
                  param2, ebx, param4, (uint32_t)quotient,
                  (uint32_t)&frame[2], 0, 0);

        c = param5;
        yreg = (int32_t)frame[1];
        edi += 1;
        esi -= 0xffu;
        ebx += 1u;
    }

    return 0;
}
