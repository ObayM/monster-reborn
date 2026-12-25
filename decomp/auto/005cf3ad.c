#include "../decomp.h"

/* the C library: compares by the language's order, ignoring case */
GAME_FN(0x5cf3ad, CDECLCALL, int, mbsnbicoll_5cf3ad, (const char *a, const char *b, uint32_t size)) {
    if (!size) return 0;
    int order = CALL(crtCompareStringA_5cf81b, GAME_VAR(uint32_t, 0xa59944), 1, a, size, b, size, GAME_VAR(uint32_t, 0xa59714));
    return order ? order - 2 : 0x7fffffff;
}
