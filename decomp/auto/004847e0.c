#include "../decomp.h"

/* constructor: installs vtable 0x5db238 and zeroes the byte at 0x08 and dword at 0x0c */
GAME_FN(0x4847e0, THISCALL, void *, sub_4847e0, (void *this))
{
    *(uint8_t *)((char *)this + 0x8) = 0;
    *(uint32_t *)((char *)this + 0xc) = 0;
    *(void **)this = (void *)0x5db238;
    return this;
}
