#include "../decomp.h"

/* the C library's strncpy */
GAME_FN(0x5c3700, CDECLCALL, char *, Crt_StrNCopy, (char *dst, const char *src, uint32_t size)) {
    uint32_t i = 0;
    for (; i < size && src[i]; i++) dst[i] = src[i];
    for (; i < size; i++) dst[i] = 0;
    return dst;
}
