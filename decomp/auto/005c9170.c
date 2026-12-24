#include "../decomp.h"

/* Finds the first character in str that appears in set, or NULL if none. */
GAME_FN(0x5c9170, CDECLCALL, uint8_t *, Str_FindFirstOf_5c9170, (uint8_t *str, uint8_t *set)) {
    uint32_t bitmap[8] = {0};
    uint32_t c;

    for (;;) {
        c = *set;
        if (c == 0) break;
        set++;
        bitmap[c >> 5] |= 1u << (c & 31);
    }

    for (;;) {
        c = *str;
        if (c == 0) return 0;
        str++;
        if ((bitmap[c >> 5] >> (c & 31)) & 1u) return str - 1;
    }
}
