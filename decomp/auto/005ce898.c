#include "../decomp.h"

/* the C library: a += b for 96-bit numbers */
GAME_FN(0x5ce898, CDECLCALL, uint32_t, UInt96_Add, (uint32_t *acc, const uint32_t *addend)) {
    if (CALL(UInt96_AddWord, acc[0], addend[0], &acc[0]) && CALL(UInt96_AddWord, acc[1], 1, &acc[1]))
        acc[2]++;
    if (CALL(UInt96_AddWord, acc[1], addend[1], &acc[1]))
        acc[2]++;
    return CALL(UInt96_AddWord, acc[2], addend[2], &acc[2]);
}
