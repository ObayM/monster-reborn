#include "../decomp.h"

/* compares *src with *self; if different, writes the lower 15 bits of *src to *out */
GAME_FN(0x4c7500, THISCALL, void, Keyed555_Copy, (uint16_t *self, uint16_t *out, uint16_t *src)) {
    uint16_t v = *src;
    if (v != *self) {
        *out = (uint16_t)(v & 0x7fff);
    }
}
