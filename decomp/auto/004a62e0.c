#include "../decomp.h"

/* constructor: installs the vtable at 0x5dc6a0 and clears the field at +0x04 */
GAME_FN(0x4a62e0, THISCALL, void *, sub_4a62e0, (void *self)) {
    *(uint32_t *)self = 0x5dc6a0;
    *(uint32_t *)((char *)self + 4) = 0;
    return self;
}
