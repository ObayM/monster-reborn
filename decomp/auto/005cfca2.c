#include "../decomp.h"

/* builds a malloc'd copy of a NULL-terminated array, converting each element via Crt_StrDuplicate */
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

    dst = (uint32_t *)CALL(Crt_Malloc, count * 4 + 4);
    if (dst == NULL) {
        CALL(Crt_FatalExit, 9);
    }

    p = dst;
    v = src[0];
    while (v != 0) {
        src++;
        *p = CALL(Crt_StrDuplicate, v);
        v = src[0];
        p++;
    }
    *p = 0;
    return dst;
}
