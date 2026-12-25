#include "../decomp.h"

/* binary search over 8-byte table entries {key, value}; on a match *match is replaced by a pointer to the value */
GAME_FN(0x5c941d, CDECLCALL, void, Locale_SearchStringTable, (int32_t table, int32_t high, int32_t *match)) {
    int32_t low = 0;
    int32_t cmp = 1;
    if (high < 0) return;
    for (;;) {
        int32_t middle;
        if (cmp == 0) return;
        middle = (high + low) / 2;
        cmp = (int32_t)CALL(Crt_StrCompareNoCase, *match, FIELD(uint32_t, table, middle * 8));
        if (cmp == 0) {
            *match = table + middle * 8 + 4;
        } else if (cmp < 0) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
        if (!(low <= high)) return;
    }
}
