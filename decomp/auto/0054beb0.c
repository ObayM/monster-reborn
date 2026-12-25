#include "../decomp.h"

/* sets three fields on an object; only positive values update the two 32-bit fields */
GAME_FN(0x54beb0, THISCALL, void, Movie_SetSize, (uint8_t *self, int32_t a, int32_t b, uint32_t c)) {
    if (a > 0) {
        *(int32_t *)(self + 0x184) = a;
    }
    if (b > 0) {
        *(int32_t *)(self + 0x188) = b;
        *(uint8_t *)(self + 0x18c) = (uint8_t)c;
        return;
    }
    *(uint8_t *)(self + 0x18c) = (uint8_t)c;
}
