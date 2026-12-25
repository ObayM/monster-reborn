#include "../decomp.h"

/* strcat: appends src to dest, returns dest */
GAME_FN(0x5c91c0, CDECLCALL, uint32_t, Crt_StrAppend, (uint8_t *dest, uint8_t *src)) {
    uint8_t *scan = dest;
    uint8_t *out;
    uint32_t word, check;
    int found = 0;

    if (((uint32_t)scan & 3) != 0) {
        do {
            uint8_t c = *scan;
            scan++;
            if (c == 0) {
                out = scan - 1;
                found = 1;
                break;
            }
        } while (((uint32_t)scan & 3) != 0);
    }
    if (!found) {
        for (;;) {
            word = *(uint32_t *)scan;
            check = 0x7efefeffu + word;
            check = (word ^ 0xffffffffu) ^ check;
            scan += 4;
            if ((check & 0x81010100u) == 0)
                continue;
            word = *(uint32_t *)(scan - 4);
            if ((word & 0xff) == 0) { out = scan - 4; break; }
            if ((word & 0xff00) == 0) { out = scan - 3; break; }
            if ((word & 0xff0000) == 0) { out = scan - 2; break; }
            if ((word & 0xff000000u) == 0) { out = scan - 1; break; }
        }
    }

    if (((uint32_t)src & 3) != 0) {
        for (;;) {
            uint8_t c = *src;
            src++;
            if (c == 0) {
                *out = c;
                return (uint32_t)dest;
            }
            *out = c;
            out++;
            if (((uint32_t)src & 3) == 0)
                break;
        }
    }

    for (;;) {
        uint32_t next = *(uint32_t *)src;
        uint32_t again;
        check = 0x7efefeffu + next;
        check = (next ^ 0xffffffffu) ^ check;
        again = *(uint32_t *)src;
        src += 4;
        if ((check & 0x81010100u) != 0) {
            if ((next & 0xff) == 0) {
                *out = (uint8_t)next;
                return (uint32_t)dest;
            }
            if ((next & 0xff00) == 0) {
                *(uint16_t *)out = (uint16_t)next;
                return (uint32_t)dest;
            }
            if ((next & 0xff0000) == 0) {
                *(uint16_t *)out = (uint16_t)next;
                out[2] = 0;
                return (uint32_t)dest;
            }
            if ((next & 0xff000000u) == 0) {
                *(uint32_t *)out = next;
                return (uint32_t)dest;
            }
        }
        *(uint32_t *)out = next;
        out += 4;
    }
}
