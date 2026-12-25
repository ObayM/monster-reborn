#include "../decomp.h"

/* packs bits from a byte stream into 9-byte groups, 8 source bytes per group, via a per-byte lookup call */
GAME_FN(0x439c90, THISCALL, void, Codec_Pack9Bit, (uint32_t self, uint8_t *src, uint32_t count, uint8_t *dst, uint32_t a4, uint32_t a5)) {
    uint32_t idx = 0;
    count &= 0xffff;
    if (count == 0) return;
    do {
        uint8_t n;
        uint8_t *p;
        if ((int32_t)(idx * 8 + 8) < (int32_t)count) {
            n = 8;
        } else {
            n = (uint8_t)((uint8_t)count - (uint8_t)((uint8_t)idx << 3));
        }
        p = dst + idx * 9;
        *(uint32_t *)p = 0;
        *(uint32_t *)(p + 4) = 0;
        p[8] = 0;
        if (n != 0) {
            uint32_t bit = 0;
            uint32_t left = n;
            do {
                uint32_t r;
                CALL_THIS(AT_Codec_ModPow16, self, (uint32_t)*src, a4, a5);
                r = CALL_THIS(AT_Codec_ModPow16, self, (uint32_t)*src, a4, a5);
                src++;
                r <<= (bit & 31);
                p[0] = (uint8_t)(p[0] | (uint8_t)r);
                p[1] = (uint8_t)(p[1] | (uint8_t)(r >> 8));
                bit++;
                p++;
                left--;
            } while (left != 0);
        }
        idx = (idx + 1) & 0xffff;
    } while ((int32_t)(idx * 8) < (int32_t)count);
}
