#include "../decomp.h"

/* parses a "name_ext.,suffix"-style string into a 0x88-byte record: three fields at 0x00, 0x40, 0x80 */
GAME_FN(0x5c4bbf, CDECLCALL, int32_t, Locale_ParseNameRecord, (char *dst, char *src)) {
    uint32_t idx;
    CALL(Crt_MemSet, dst, 0, 0x88);
    if (*src == '\0') {
        return 0;
    }
    if (*src == '.' && src[1] != '\0') {
        CALL(Crt_StrCopy, dst + 0x80, src + 1);
        return 0;
    }
    idx = 0;
    for (;;) {
        int32_t count = (int32_t)CALL(Crt_StrSpanNotIn, src, STR(0x5ddd40, "_.,"));
        char c;
        char *p;
        char *d;
        if (count == 0) {
            return -1;
        }
        p = src + count;
        c = *p;
        if (idx == 0) {
            if (count >= 0x40) return -1;
            if (c == '.') return -1;
            d = dst;
        } else if (idx == 1) {
            if (count >= 0x40) return -1;
            if (c == '_') return -1;
            d = dst + 0x40;
        } else if (idx == 2) {
            if (c != '\0' && c != ',') return -1;
            d = dst + 0x80;
        } else {
            return -1;
        }
        CALL(Crt_StrNCopy, d, src, count);
        if (c == ',') return 0;
        if (c == '\0') return 0;
        idx++;
        src = p + 1;
    }
}
