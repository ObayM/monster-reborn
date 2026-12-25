#include "../decomp.h"

/* forwards to virtual slot 0x10 of the object 0x3c before the adjusted this pointer */
GAME_FN(0x490cc0, THISCALL, uint32_t, Music_GetDurationMs, (uint32_t self)) {
    uint32_t base = self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t obj = *(uint32_t *)(uintptr_t)(base - 0x3c);

    if (obj != 0) {
        uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
        uint32_t fn = *(uint32_t *)(uintptr_t)(vtbl + 0x10);
        return CALL_THIS(fn, obj);
    }
    return 0;
}
