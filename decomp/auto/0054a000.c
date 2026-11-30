#include "../decomp.h"

/* LZSS-style decompressor: 4096-byte ring buffer in this+4, flag byte with 0xff00 sentinel, 12-bit offset / 4-bit length match codes */
GAME_FN(0x54a000, THISCALL, uint32_t, Lzss_Decompress_54a000, (uint8_t *self, uint8_t *src, uint8_t **pdst, int32_t size, int32_t flag)) {
    uint8_t *dst;
    uint32_t pos, flags, i;
    uint32_t k;
    if (size == 0) {
        return 1;
    }
    if ((uint8_t)flag != 0) {
        *pdst = (uint8_t *)CALL_CDECL(0x54a1d0, size);
    }
    dst = *pdst;
    for (k = 0; k < 0x404; k++) {
        ((uint32_t *)(self + 4))[k] = 0;
    }
    self[4 + 0x1010] = 0;
    pos = 0xfee;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            flags = 0xff00u | *src;
            src++;
        }
        if (flags & 1) {
            uint8_t b = *src++;
            *dst++ = b;
            size--;
            if (size == 0) return 0;
            self[4 + pos] = b;
            pos = (pos + 1) & 0xfff;
        } else {
            uint32_t b1 = *src++;
            uint32_t b2 = *src++;
            uint32_t off = b1 | ((b2 & 0xf0) << 4);
            int32_t cnt = (int32_t)(b2 & 0xf) + 2;
            for (i = 0; (int32_t)i <= cnt; i++) {
                uint8_t b = self[4 + ((i + off) & 0xfff)];
                *dst++ = b;
                size--;
                if (size == 0) return 0;
                self[4 + pos] = b;
                pos = (pos + 1) & 0xfff;
            }
        }
    }
}
