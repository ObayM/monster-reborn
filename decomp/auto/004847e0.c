#include "../decomp.h"

/* constructor: installs vtable Screen_Vtable and zeroes the byte at 0x08 and dword at 0x0c */
GAME_FN(0x4847e0, THISCALL, void *, Screen_Construct, (void *this))
{
    *(uint8_t *)((char *)this + 0x8) = 0;
    *(uint32_t *)((char *)this + 0xc) = 0;
    *(void **)this = (void *)ADDR(Screen_Vtable);
    return this;
}
