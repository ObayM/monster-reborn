#include "../types/surface.h"

/* forwarder preserving the this pointer and forwarding six stack arguments */
GAME_FN(0x41ad50, THISCALL, uint32_t, Surface_CopyKeyedThunk, (Surface *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)) {
    return CALL(Surface_CopyKeyed, self, a1, a2, a3, a4, a5, a6);
}
