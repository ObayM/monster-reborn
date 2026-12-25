#include "../decomp.h"

/* checks whether object a satisfies the flag/identity requirements given by b and c */
GAME_FN(0x5c67dc, CDECLCALL, uint32_t, Exception_TypeMatches, (const uint8_t *a, const uint8_t *b, const uint8_t *c)) {
    uint8_t *p1 = *(uint8_t **)(a + 4);
    if (p1 == NULL || p1[8] == 0)
        return 1;

    uint8_t *p2 = *(uint8_t **)(b + 4);
    if (p1 != p2) {
        if (CALL(Crt_StrCmp, p1 + 8, p2 + 8) != 0)
            return 0;
    }

    if ((b[0] & 2) && !(a[0] & 8))
        return 0;

    uint8_t v = *c;
    if ((v & 1) && !(a[0] & 1))
        return 0;
    if ((v & 2) && !(a[0] & 2))
        return 0;

    return 1;
}
