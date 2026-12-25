#include "../decomp.h"

GAME_FN(0x490ce0, THISCALL, uint32_t, Music_GetVolume, (uint32_t self))
{
    uint32_t base = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t obj = *(uint32_t *)(uintptr_t)(base - 0x18);
    if (obj == 0) return *(uint32_t *)(uintptr_t)(base - 0x28);

    uint32_t found = base;
    uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
    uint32_t failed = CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x18), obj, (uint32_t)(uintptr_t)&found);
    return failed ? 0 : found;
}
