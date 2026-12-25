#include "../decomp.h"

/* parses a "name_ext.,suffix"-style string into a 0x88-byte record: three fields at 0x00, 0x40, 0x80 */
GAME_FN(0x5c4bbf, CDECLCALL, int32_t, Locale_ParseNameRecord, (char *dst, char *src)) {
    uint32_t field;
    CALL(Crt_MemSet, dst, 0, 0x88);
    if (*src == '\0') {
        return 0;
    }
    if (*src == '.' && src[1] != '\0') {
        CALL(Crt_StrCopy, dst + 0x80, src + 1);
        return 0;
    }
    field = 0;
    for (;;) {
        int32_t count = (int32_t)CALL(Crt_StrSpanNotIn, src, STR(0x5ddd40, "_.,"));
        char sep;
        char *after;
        char *to;
        if (count == 0) {
            return -1;
        }
        after = src + count;
        sep = *after;
        if (field == 0) {
            if (count >= 0x40) return -1;
            if (sep == '.') return -1;
            to = dst;
        } else if (field == 1) {
            if (count >= 0x40) return -1;
            if (sep == '_') return -1;
            to = dst + 0x40;
        } else if (field == 2) {
            if (sep != '\0' && sep != ',') return -1;
            to = dst + 0x80;
        } else {
            return -1;
        }
        CALL(Crt_StrNCopy, to, src, count);
        if (sep == ',') return 0;
        if (sep == '\0') return 0;
        field++;
        src = after + 1;
    }
}
