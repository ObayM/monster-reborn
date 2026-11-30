#include "../decomp.h"

/* constructor: installs the vtable at 0x5dcc90 and zeroes the field at +0x04 */
GAME_FN(0x54d420, THISCALL, void *, Object_Ctor_54d420, (void *self))
{
    *(uint32_t *)self = 0x5dcc90;
    *(uint32_t *)((uint8_t *)self + 0x4) = 0;
    return self;
}
