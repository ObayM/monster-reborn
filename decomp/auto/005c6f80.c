#include "../decomp.h"

/* the C library's strcmp */
GAME_FN(0x5c6f80, CDECLCALL, int, Crt_StrCmp, (const uint8_t *a, const uint8_t *b)) {
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b ? 0 : *a < *b ? -1 : 1;
}
