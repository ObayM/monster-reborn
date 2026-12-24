#include "../decomp.h"

/* builds a malloc'd copy of a NULL-terminated array, converting each element via 0x5cfe01 */
GAME_FN(0x5cfca2, CDECLCALL, uint32_t *, Array_ConvertCopy_5cfca2, (uint32_t *src)) {
    uint32_t count = 0;
    uint32_t *dst;
    uint32_t *p;
    uint32_t v;

    if (src == NULL) {
        return NULL;
    }

    if (src[0] != 0) {
        p = src + 1;
        count = 0;
        do {
            v = *p;
            count++;
            p++;
        } while (v != 0);
    }

    dst = (uint32_t *)CALL_CDECL(0x5c5b32, count * 4 + 4);
    if (dst == NULL) {
        CALL_CDECL(0x5c5f60, 9);
    }

    p = dst;
    v = src[0];
    while (v != 0) {
        src++;
        *p = CALL_CDECL(0x5cfe01, v);
        v = src[0];
        p++;
    }
    *p = 0;
    return dst;
}
