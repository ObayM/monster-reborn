#include "../decomp.h"

/* strcat: appends src to dest, returns dest */
GAME_FN(0x5c91c0, CDECLCALL, uint32_t, strcat_5c91c0, (uint8_t *dest, uint8_t *src)) {
    uint8_t *p = dest;
    uint8_t *d;
    uint32_t w, t;
    int found = 0;

    if (((uint32_t)p & 3) != 0) {
        do {
            uint8_t c = *p;
            p++;
            if (c == 0) {
                d = p - 1;
                found = 1;
                break;
            }
        } while (((uint32_t)p & 3) != 0);
    }
    if (!found) {
        for (;;) {
            w = *(uint32_t *)p;
            t = 0x7efefeffu + w;
            t = (w ^ 0xffffffffu) ^ t;
            p += 4;
            if ((t & 0x81010100u) == 0)
                continue;
            w = *(uint32_t *)(p - 4);
            if ((w & 0xff) == 0) { d = p - 4; break; }
            if ((w & 0xff00) == 0) { d = p - 3; break; }
            if ((w & 0xff0000) == 0) { d = p - 2; break; }
            if ((w & 0xff000000u) == 0) { d = p - 1; break; }
        }
    }

    if (((uint32_t)src & 3) != 0) {
        for (;;) {
            uint8_t c = *src;
            src++;
            if (c == 0) {
                *d = c;
                return (uint32_t)dest;
            }
            *d = c;
            d++;
            if (((uint32_t)src & 3) == 0)
                break;
        }
    }

    for (;;) {
        uint32_t a = *(uint32_t *)src;
        uint32_t s;
        t = 0x7efefeffu + a;
        t = (a ^ 0xffffffffu) ^ t;
        s = *(uint32_t *)src;
        src += 4;
        if ((t & 0x81010100u) != 0) {
            if ((s & 0xff) == 0) {
                *d = (uint8_t)s;
                return (uint32_t)dest;
            }
            if ((s & 0xff00) == 0) {
                *(uint16_t *)d = (uint16_t)s;
                return (uint32_t)dest;
            }
            if ((s & 0xff0000) == 0) {
                *(uint16_t *)d = (uint16_t)s;
                d[2] = 0;
                return (uint32_t)dest;
            }
            if ((s & 0xff000000u) == 0) {
                *(uint32_t *)d = s;
                return (uint32_t)dest;
            }
        }
        *(uint32_t *)d = s;
        d += 4;
    }
}
