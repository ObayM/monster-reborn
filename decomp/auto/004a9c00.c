#include "../decomp.h"

/* invokes a two-byte-out method on the singleton at Surface_Registry; the pushed ECX (the incoming this) is the scratch slot */
GAME_FN(0x4a9c00, THISCALL, uint32_t, Surface_ConstructRegistry, (uint32_t self)) {
    uint32_t scratch = self;
    return CALL(SurfaceSet_Construct, 0x5f6d78u, (uint8_t *)&scratch + 3, (uint8_t *)&scratch + 2);
}
