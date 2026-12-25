#include "../decomp.h"

/* binary search over 8-byte entries {key, value}; on match stores pointer to value in *out */
GAME_FN(0x5c941d, CDECLCALL, void, Locale_SearchStringTable, (int32_t base, int32_t hi, int32_t *out)) {
    int32_t lo = 0;
    int32_t r = 1;
    if (hi < 0) return;
    for (;;) {
        int32_t mid;
        if (r == 0) return;
        mid = (hi + lo) / 2;
        r = (int32_t)CALL(Crt_StrCompareNoCase, *out, FIELD(uint32_t, base, mid * 8));
        if (r == 0) {
            *out = base + mid * 8 + 4;
        } else if (r < 0) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
        if (!(lo <= hi)) return;
    }
}
