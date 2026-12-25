#include "../decomp.h"

GAME_FN(0x5bde10, CDECLCALL, uint32_t, MemCopy, (uint32_t *dst, uint32_t *src, uint32_t size)) {
    uint32_t count = size >> 2;
    while (count != 0) {
        *dst++ = *src++;
        count--;
    }
    uint8_t *bytes_dst = (uint8_t *)dst;
    uint8_t *bytes_src = (uint8_t *)src;
    count = size & 3;
    while (count != 0) {
        *bytes_dst++ = *bytes_src++;
        count--;
    }
    return size;
}
