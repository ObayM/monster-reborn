#include "../decomp.h"

/* swaps n bytes between two buffers */
GAME_FN(0x5c408b, CDECLCALL, void, MemSwap_5c408b, (uint8_t *a, uint8_t *b, int32_t n)) {
    if (a != b) {
        while (n != 0) {
            uint8_t t = *a;
            *a = *b;
            a++;
            *b = t;
            b++;
            n--;
        }
    }
}
