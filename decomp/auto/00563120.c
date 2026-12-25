#include "../decomp.h"

/* Bytes read so far. */
GAME_FN(0x563120, THISCALL, uint32_t, TextStyle_GetPosition, (void *self)) {
    return FIELD(uint32_t, self, 0x68) - FIELD(uint32_t, self, 0x6c);
}
