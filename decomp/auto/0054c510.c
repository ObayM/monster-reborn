#include "../decomp.h"

/* 16-bit element memmove with overlap handling */
GAME_FN(0x54c510, CDECLCALL, uint32_t, WideString_MoveChars, (uint32_t dst, uint32_t src, uint32_t count)) {
    uint32_t remaining = count;
    uint32_t out;
    uint32_t in;

    if (src < dst) {
        uint32_t src_end = src + remaining * 2u;
        if (dst < src_end) {
            /* the ranges overlap: copy backwards from the end */
            out = dst + remaining * 2u;
            in = src_end;
            if (remaining != 0u) {
                do {
                    uint16_t value = *(uint16_t *)(in - 2u);
                    in -= 2u;
                    out -= 2u;
                    remaining -= 1u;
                    *(uint16_t *)out = value;
                } while (remaining != 0u);
            }
            return dst;
        }
    }

    out = dst;
    in = src;
    if (remaining != 0u) {
        do {
            uint16_t value = *(uint16_t *)in;
            in += 2u;
            *(uint16_t *)out = value;
            out += 2u;
            remaining -= 1u;
        } while (remaining != 0u);
    }
    return dst;
}
