#include "../decomp.h"

/* fills a 256-entry palette in dst: ten greys and their complements, the picture's own colors after them, the rest zeroed */
GAME_FN(0x546b50, THISCALL, uint32_t, Picture_GetPalette, (void *self, uint8_t *dst))
{
    uint8_t *src;
    uint16_t depth;
    uint32_t colors;
    uint32_t i;
    uint32_t end;
    uint32_t filled;
    uint32_t left;
    uint8_t *in;
    uint8_t *out;

    src = FIELD(uint8_t *, self, 8);
    if (!src) return 1;
    depth = *(uint16_t *)(src + 0xe);
    if (depth > 8) return 2;

    switch (depth) {
        case 1: colors = 2; break;
        case 2: colors = 4; break;
        case 4: colors = 0x10; break;
        case 8: colors = 0xec; break;
        default: colors = ORIG_STACK(uint32_t, 4); break;
    }

    for (i = 0; i < 10; i++) {
        uint8_t *front = dst + i * 4;
        uint8_t *back = dst + (i ^ 0xff) * 4;
        front[3] = 2;
        front[0] = (uint8_t)i;
        front[1] = 0;
        front[2] = 0;
        back[3] = 2;
        back[0] = (uint8_t)(~i);
        back[1] = 0;
        back[2] = 0;
    }

    end = colors + 0xa;
    filled = 0xa;
    if ((int32_t)end > 0xa) {
        left = end - 0xa;
        filled = left + 0xa;
        in = src + 0x29;
        out = dst + 0x29;
        do {
            out[2] = 5;
            out[-1] = in[1];
            out[0] = in[0];
            out[1] = in[-1];
            in += 4;
            out += 4;
        } while (--left != 0);
        if ((int32_t)filled >= 0xf6) return 0;
    }

    out = dst + filled * 4 + 1;
    left = 0xf6 - filled;
    do {
        out[2] = 0;
        out[-1] = 0;
        out[0] = 0;
        out[1] = 0;
        out += 4;
    } while (--left != 0);
    return 0;
}
