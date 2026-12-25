#include "../decomp.h"

/* stores the source pixel at out only when it differs from this key, keeping the 15 colour bits */
GAME_FN(0x4c7500, THISCALL, void, Keyed555_Copy, (uint16_t *self, uint16_t *out, const uint16_t *src)) {
    uint16_t v = *src;
    if (v != *self) {
        *out = v & 0x7fff;
    }
}
