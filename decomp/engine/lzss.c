/* Decompression */
#include "../decomp.h"

/* LZSS-style decompressor: 4096-byte ring buffer in this+4, flag byte with 0xff00 sentinel, 12-bit offset / 4-bit length match codes */
GAME_FN(0x54a000, THISCALL, uint32_t, Lzss_Decompress, (uint8_t *self, uint8_t *src, uint8_t **pdst, int32_t size, int32_t flag)) {
    uint8_t *dst;
    uint32_t ring_pos, flags;
    if (size == 0) {
        return 1;
    }
    if ((uint8_t)flag != 0) {
        *pdst = (uint8_t *)CALL(Mem_Alloc, size);
    }
    dst = *pdst;
    for (uint32_t k = 0; k < 0x404; k++) {
        ((uint32_t *)(self + 4))[k] = 0;
    }
    self[4 + 0x1010] = 0;
    ring_pos = 0xfee;
    flags = 0;
    for (;;) {
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            flags = 0xff00u | *src++;
        }
        if (flags & 1) {
            uint8_t byte = *src++;
            *dst++ = byte;
            size--;
            if (size == 0) return 0;
            self[4 + ring_pos] = byte;
            ring_pos = (ring_pos + 1) & 0xfff;
        } else {
            uint32_t offset = src[0] | ((src[1] & 0xf0) << 4);
            int32_t count = (src[1] & 0xf) + 2;
            src += 2;
            for (int32_t i = 0; i <= count; i++) {
                uint8_t byte = self[4 + ((i + offset) & 0xfff)];
                *dst++ = byte;
                size--;
                if (size == 0) return 0;
                self[4 + ring_pos] = byte;
                ring_pos = (ring_pos + 1) & 0xfff;
            }
        }
    }
}
