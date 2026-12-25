#include "../decomp.h"

/* builds a malloc'd copy of a NULL-terminated array, converting each element via Str_Duplicate */
GAME_FN(0x5cfca2, CDECLCALL, uint32_t *, Array_ConvertCopy, (uint32_t *src)) {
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

    dst = (uint32_t *)CALL(malloc_5c5b32, count * 4 + 4);
    if (dst == NULL) {
        CALL(amsg_exit, 9);
    }

    p = dst;
    v = src[0];
    while (v != 0) {
        src++;
        *p = CALL(Str_Duplicate, v);
        v = src[0];
        p++;
    }
    *p = 0;
    return dst;
}
