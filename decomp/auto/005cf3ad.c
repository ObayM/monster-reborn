#include "../decomp.h"

/* the C library: compares by the language's order, ignoring case */
GAME_FN(0x5cf3ad, CDECLCALL, int, String_CompareMbNoCase, (const char *a, const char *b, uint32_t size)) {
    if (!size) return 0;
    int order = CALL(String_CompareA, Codepage_Lcid, 1, a, size, b, size, Codepage_Current);
    return order ? order - 2 : 0x7fffffff;
}
