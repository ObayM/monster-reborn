#include "../decomp.h"

/* frees the buffer at +4 and clears pointer and two adjacent fields */
GAME_FN(0x45b9f0, THISCALL, void, Buffer_Free_45b9f0, (void *self)) {
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
