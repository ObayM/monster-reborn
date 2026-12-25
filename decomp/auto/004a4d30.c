#include "../decomp.h"

/* copies two fields out of the object; returns 1 (and writes nothing) if the object has no data */
GAME_FN(0x4a4d30, THISCALL, uint32_t, Dib_GetSize, (void *self, uint32_t *outA, uint32_t *outB)) {
    if (FIELD(uint32_t, self, 0x18) == 0) {
        return 1;
    }
    *outA = FIELD(uint32_t, self, 0x08);
    *outB = FIELD(uint32_t, self, 0x0c);
    return 0;
}
