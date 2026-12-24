#include "../decomp.h"

/* the C library: a += b for 96-bit numbers */
GAME_FN(0x5ce898, CDECLCALL, uint32_t, add_12_5ce898, (uint32_t *a, const uint32_t *b)) {
    if (CALL_CDECL(0x5ce877, a[0], b[0], &a[0]) && CALL_CDECL(0x5ce877, a[1], 1, &a[1])) a[2]++;
    if (CALL_CDECL(0x5ce877, a[1], b[1], &a[1])) a[2]++;
    return CALL_CDECL(0x5ce877, a[2], b[2], &a[2]);
}
