#include "../decomp.h"

/* constructor: installs the vtable at Clipper_Vtable and clears the field at +0x04 */
GAME_FN(0x4a62e0, THISCALL, void *, Clipper_Construct, (void *self)) {
    *(uint32_t *)self = ADDR(Clipper_Vtable);
    *(uint32_t *)((char *)self + 4) = 0;
    return self;
}
