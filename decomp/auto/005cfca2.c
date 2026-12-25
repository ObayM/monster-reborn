#include "../decomp.h"

/* builds a malloc'd copy of a NULL-terminated array, converting each element via Crt_StrDuplicate */
GAME_FN(0x5cfca2, CDECLCALL, uint32_t *, Array_ConvertCopy, (uint32_t *src)) {
    if (src == NULL) return NULL;

    uint32_t count = 0;
    if (src[0] != 0) {
        uint32_t *scan = src + 1;
        do {
            count++;
        } while (*scan++ != 0);
    }

    uint32_t *dst = (uint32_t *)CALL(Crt_Malloc, count * 4 + 4);
    if (dst == NULL) CALL(Crt_FatalExit, 9);

    uint32_t *out = dst;
    uint32_t item = src[0];
    while (item != 0) {
        src++;
        *out++ = CALL(Crt_StrDuplicate, item);
        item = *src;
    }
    *out = 0;
    return dst;
}
