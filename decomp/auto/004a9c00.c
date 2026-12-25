#include "../decomp.h"

/* builds the singleton Surface_Registry in place; the two byte pointers land inside this, so the pushed
 * ECX (the incoming this) doubles as the scratch slot they point at */
GAME_FN(0x4a9c00, THISCALL, uint32_t, Surface_ConstructRegistry, (uint32_t self)) {
    uint32_t scratch = self;
    return CALL(SurfaceSet_Construct, &Surface_Registry, (uint8_t *)&scratch + 3, (uint8_t *)&scratch + 2);
}
