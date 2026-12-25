#include "../decomp.h"

/* builds a 256x4-byte descriptor table in dst from the object's kind and source table */
GAME_FN(0x546b50, THISCALL, uint32_t, Picture_GetPalette, (void *self, uint8_t *dst))
{
    uint8_t *src;
    uint16_t kind;
    uint32_t limit;
    uint32_t i;
    uint32_t edx_u;
    uint32_t ebp;
    uint32_t count;
    uint8_t *s;
    uint8_t *d;

    src = *(uint8_t **)((uint8_t *)self + 8);
    if (src == 0) return 1;
    kind = *(uint16_t *)(src + 0xe);
    if (kind > 8) return 2;

    switch (kind) {
        case 1: limit = 2; break;
        case 2: limit = 4; break;
        case 4: limit = 0x10; break;
        case 8: limit = 0xec; break;
        default: limit = ORIG_STACK(uint32_t, 4); break;
    }

    for (i = 0; i < 10; i++) {
        uint8_t *front = dst + i * 4;
        uint8_t *back = dst + (i ^ 0xffu) * 4;
        front[3] = 2;
        front[0] = (uint8_t)i;
        front[1] = 0;
        front[2] = 0;
        back[3] = 2;
        back[0] = (uint8_t)(~i);
        back[1] = 0;
        back[2] = 0;
    }

    edx_u = limit + 0xau;
    ebp = 0xa;
    if ((int32_t)edx_u > 0xa) {
        count = edx_u - 0xau;
        ebp = count + 0xa;
        s = src + 0x29;
        d = dst + 0x29;
        do {
            uint8_t dl;
            d[2] = 5;
            dl = s[1];
            d[-1] = dl;
            dl = s[0];
            d[0] = dl;
            dl = s[-1];
            d[1] = dl;
            s += 4;
            d += 4;
        } while (--count != 0);
        if ((int32_t)ebp >= 0xf6) return 0;
    }

    {
        uint8_t *p = dst + ebp * 4 + 1;
        uint32_t n = 0xf6 - ebp;
        do {
            p[2] = 0;
            p[-1] = 0;
            p[0] = 0;
            p[1] = 0;
            p += 4;
        } while (--n != 0);
    }
    return 0;
}
